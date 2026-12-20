#pragma once
// Real mesh vertex/triangle scanner.
//
// Walks the live MeshContentProvider LRU cache (LRUHolder -> MemEnforcedLRUCache ->
// linked list of LRUNode -> CachedItem -> FileMeshData) to pull ACTUAL mesh vertex
// and face data straight out of the Roblox client's memory, keyed by AssetID.
// Resolves each player's body parts (MeshPart / SpecialMesh / CharacterMesh) to an
// AssetID, looks the mesh up in the scanned cache, builds a world-space transformed
// MeshGeometry (feeding the existing thenwefuckin::visual::set_player_mesh API) so
// Mesh Chams render the player's REAL mesh instead of the box/capsule rig proxy.
#include <cstdint>
#include <string>
#include <vector>
#include <unordered_map>
#include <mutex>
#include <thread>
#include <atomic>
#include <chrono>
#include <cstring>
#include "../struct/offsets.h"
#include "cache.h"
#include "../../features/visual/core/visual.h"

namespace thenwefuckin::meshscan
{
	struct raw_mesh
	{
		std::vector<visual::MeshVertex> vertices;
		std::vector<std::uint32_t> indices;
	};

	// AssetID -> captured mesh data (world-agnostic, local mesh-space).
	inline std::unordered_map<std::uint64_t, raw_mesh> g_mesh_cache;
	inline std::mutex g_mesh_cache_mtx;
	inline std::atomic<bool> g_scanner_running{ false };
	inline std::atomic<bool> g_stop_scanner{ false };

	// Diagnostics so the UI can explain WHY GPU mesh chams shows nothing instead
	// of silently doing nothing: did we find the MeshContentProvider at all, how
	// many assets has the scanner captured, and why did the last
	// build_character_mesh() call for a given character fail (no parts resolved,
	// no asset id resolvable, or asset id not yet present in the cache).
	struct Diag {
		std::atomic<bool> provider_found{ false };
		std::atomic<std::uint64_t> cache_size{ 0 };
		std::atomic<std::uint64_t> last_scan_captured{ 0 };
		std::atomic<std::uint64_t> parts_seen{ 0 };
		std::atomic<std::uint64_t> parts_with_asset_id{ 0 };
		std::atomic<std::uint64_t> parts_with_cached_mesh{ 0 };
	};
	inline Diag g_diag;

	// Roblox FileMeshData vertex record: stride 40 bytes, first 12 bytes = position (x,y,z floats).
	inline constexpr std::size_t kVertexStride = 40;
	// Face record: stride 12 bytes = 3x uint32 indices.
	inline constexpr std::size_t kFaceStride = 12;

	inline std::uintptr_t find_mesh_content_provider()
	{
		if (!g_ctx.datamodel.addr)
			return 0;
		node mcp = g_ctx.datamodel.find_child_of_class("MeshContentProvider");
		if (mcp.addr)
			return mcp.addr;
		// Fallback: some builds nest it one level under a ContentProvider/AssetService child.
		for (auto& child : g_ctx.datamodel.children())
		{
			node found = child.find_child_of_class("MeshContentProvider");
			if (found.addr)
				return found.addr;
		}
		return 0;
	}

	inline bool capture_node(std::uintptr_t assetId, std::uintptr_t cachedItem)
	{
		if (!assetId || !cachedItem)
			return false;

		std::uintptr_t fmd = g_proc->read<std::uintptr_t>(cachedItem + Offsets::CachedItem::FileMeshData);
		if (!fmd)
			return false;

		std::uintptr_t vFirst = g_proc->read<std::uintptr_t>(fmd + Offsets::FileMeshData::Vertices);
		std::uintptr_t vLast = g_proc->read<std::uintptr_t>(fmd + Offsets::FileMeshData::VerticesEnd);
		std::uintptr_t fFirst = g_proc->read<std::uintptr_t>(fmd + Offsets::FileMeshData::Faces);
		std::uintptr_t fLast = g_proc->read<std::uintptr_t>(fmd + Offsets::FileMeshData::FacesEnd);

		if (!vFirst || !fFirst || vLast <= vFirst || fLast <= fFirst)
			return false;

		std::size_t vertBytes = vLast - vFirst;
		std::size_t faceBytes = fLast - fFirst;
		std::size_t vertCount = vertBytes / kVertexStride;
		std::size_t faceCount = faceBytes / kFaceStride;

		// Sanity bounds: real character/accessory meshes are small; reject corrupt reads.
		if (vertCount == 0 || vertCount > 60000 || faceCount == 0 || faceCount > 120000)
			return false;

		std::vector<std::uint8_t> vbuf(vertBytes);
		if (!g_proc->read_buf(vFirst, vbuf.data(), vertBytes))
			return false;
		std::vector<std::uint8_t> fbuf(faceBytes);
		if (!g_proc->read_buf(fFirst, fbuf.data(), faceBytes))
			return false;

		raw_mesh mesh;
		mesh.vertices.reserve(vertCount);
		for (std::size_t i = 0; i < vertCount; ++i)
		{
			float pos[3];
			std::memcpy(pos, vbuf.data() + i * kVertexStride, sizeof(pos));
			mesh.vertices.push_back(visual::MeshVertex{ pos[0], pos[1], pos[2] });
		}

		mesh.indices.reserve(faceCount * 3);
		for (std::size_t i = 0; i < faceCount; ++i)
		{
			std::uint32_t idx[3];
			std::memcpy(idx, fbuf.data() + i * kFaceStride, sizeof(idx));
			if (idx[0] >= vertCount || idx[1] >= vertCount || idx[2] >= vertCount)
				continue;
			mesh.indices.push_back(idx[0]);
			mesh.indices.push_back(idx[1]);
			mesh.indices.push_back(idx[2]);
		}

		if (mesh.indices.size() < 3)
			return false;

		std::lock_guard<std::mutex> lock(g_mesh_cache_mtx);
		g_mesh_cache[(std::uint64_t)assetId] = std::move(mesh);
		g_diag.cache_size = g_mesh_cache.size();
		return true;
	}

	// Walks the single linked list: MCP -> LRUHolder -> MemEnforcedLRUCache -> Head -> LRUNode chain.
	inline std::size_t perform_scan_once()
	{
		std::uintptr_t mcp = find_mesh_content_provider();
		g_diag.provider_found = (mcp != 0);
		if (!mcp)
			return 0;

		std::uintptr_t lruHolder = g_proc->read<std::uintptr_t>(mcp + Offsets::MeshContentProvider::LRUHolder);
		if (!lruHolder)
			return 0;

		std::uintptr_t lruCache = g_proc->read<std::uintptr_t>(lruHolder + Offsets::LRUHolder::MemEnforcedLRUCache);
		if (!lruCache)
			return 0;

		std::uintptr_t node_ptr = g_proc->read<std::uintptr_t>(lruCache + Offsets::MemEnforcedLRUCache::Head);
		std::size_t captured = 0;
		std::size_t guard = 0;
		const std::uintptr_t start = node_ptr;

		while (node_ptr && guard < 20000)
		{
			++guard;
			std::uintptr_t assetId = g_proc->read<std::uintptr_t>(node_ptr + Offsets::LRUNode::AssetID);
			std::uintptr_t cachedItem = g_proc->read<std::uintptr_t>(node_ptr + Offsets::LRUNode::CachedItem);
			if (assetId && cachedItem)
			{
				if (capture_node(assetId, cachedItem))
					++captured;
			}
			std::uintptr_t next = g_proc->read<std::uintptr_t>(node_ptr + Offsets::LRUNode::Next);
			if (!next || next == start)
				break;
			node_ptr = next;
		}
		g_diag.last_scan_captured = captured;
		return captured;
	}

	inline void scan_thread_main()
	{
		g_scanner_running = true;
		while (!g_stop_scanner)
		{
			if (g_proc && g_proc->connected() && g_ctx.datamodel.addr)
				perform_scan_once();
			for (int i = 0; i < 40 && !g_stop_scanner; ++i)
				std::this_thread::sleep_for(std::chrono::milliseconds(100));
		}
		g_scanner_running = false;
	}

	inline void start_scanner()
	{
		if (g_scanner_running)
			return;
		g_stop_scanner = false;
		std::thread(scan_thread_main).detach();
	}

	inline void stop_scanner()
	{
		g_stop_scanner = true;
	}

	// ---- Per-part MeshId resolution -------------------------------------------------

	inline std::uint64_t to_asset_id(const std::string& contentId)
	{
		// Roblox content ids look like "rbxassetid://123456789" or "http://.../asset/?id=123456789".
		if (contentId.empty())
			return 0;
		std::size_t pos = contentId.find_last_of("=/");
		std::string digits = (pos != std::string::npos) ? contentId.substr(pos + 1) : contentId;
		std::uint64_t id = 0;
		for (char c : digits)
		{
			if (c < '0' || c > '9')
				continue;
			id = id * 10 + (std::uint64_t)(c - '0');
		}
		return id;
	}

	inline std::uint64_t resolve_meshpart_asset(const node& part)
	{
		if (!part.addr)
			return 0;
		std::string s = g_proc->read_game_string(part.addr + Offsets::MeshPart::MeshId);
		return to_asset_id(s);
	}

	inline std::uint64_t resolve_specialmesh_asset(const node& specialMesh)
	{
		if (!specialMesh.addr)
			return 0;
		std::string s = g_proc->read_game_string(specialMesh.addr + Offsets::SpecialMesh::MeshId);
		return to_asset_id(s);
	}

	inline std::uint64_t resolve_charactermesh_asset(const node& characterMesh)
	{
		if (!characterMesh.addr)
			return 0;
		std::string s = g_proc->read_game_string(characterMesh.addr + Offsets::CharacterMesh::MeshId);
		return to_asset_id(s);
	}

	// Tries, in priority order: direct MeshPart.MeshId -> SpecialMesh child -> sibling
	// CharacterMesh override (R6). Returns 0 if nothing resolvable.
	inline std::uint64_t resolve_part_mesh_asset(const node& part, const node& character)
	{
		if (!part.addr)
			return 0;

		if (part.class_name() == "MeshPart")
		{
			std::uint64_t id = resolve_meshpart_asset(part);
			if (id)
				return id;
		}

		node specialMesh = part.find_child_of_class("SpecialMesh");
		if (specialMesh.addr)
		{
			std::uint64_t id = resolve_specialmesh_asset(specialMesh);
			if (id)
				return id;
		}

		if (character.addr)
		{
			for (auto& sib : character.children())
			{
				if (sib.class_name() != "CharacterMesh")
					continue;
				std::int32_t bodyPart = g_proc->read<std::int32_t>(sib.addr + Offsets::CharacterMesh::BodyPart);
				(void)bodyPart; // matching by body part index requires enum map; name match is used instead.
				if (sib.name() == part.name())
				{
					std::uint64_t id = resolve_charactermesh_asset(sib);
					if (id)
						return id;
				}
			}
		}

		return 0;
	}

	inline bool try_get_mesh(std::uint64_t assetId, raw_mesh& out)
	{
		if (!assetId)
			return false;
		std::lock_guard<std::mutex> lock(g_mesh_cache_mtx);
		auto it = g_mesh_cache.find(assetId);
		if (it == g_mesh_cache.end())
			return false;
		out = it->second;
		return true;
	}

	// Builds a single world-space MeshGeometry out of every resolvable limb mesh for
	// one character, transforming each part's local mesh-space vertices by that part's
	// live CFrame (rotation + position) and MeshPart/SpecialMesh scale.
	inline bool build_character_mesh(const node& character, visual::MeshGeometry& outGeometry)
	{
		if (!character.addr)
			return false;

		outGeometry.vertices.clear();
		outGeometry.indices.clear();

		bool any = false;
		for (auto& part : character.children())
		{
			std::string cls = part.class_name();
			if (cls != "MeshPart" && cls != "Part" && cls != "UnionOperation")
				continue;

			std::uintptr_t prim = part.primitive();
			if (!prim)
				continue;

			g_diag.parts_seen++;

			std::uint64_t assetId = resolve_part_mesh_asset(part, character);
			if (!assetId)
				continue;

			g_diag.parts_with_asset_id++;

			raw_mesh mesh;
			if (!try_get_mesh(assetId, mesh))
				continue;

			g_diag.parts_with_cached_mesh++;

			math::frame cf = part.cframe();
			math::vec3 pos = part.position();

			// Scale: MeshPart stores its baked size directly; SpecialMesh scales a unit mesh.
			math::vec3 scale{ 1.f, 1.f, 1.f };
			if (cls == "MeshPart")
			{
				math::vec3 size = g_proc->read<math::vec3>(prim + Offsets::Primitive::Size);
				scale = size;
			}
			else
			{
				node specialMesh = part.find_child_of_class("SpecialMesh");
				if (specialMesh.addr)
					scale = g_proc->read<math::vec3>(specialMesh.addr + Offsets::SpecialMesh::Scale);
			}

			std::uint32_t baseIndex = (std::uint32_t)outGeometry.vertices.size();
			outGeometry.vertices.reserve(outGeometry.vertices.size() + mesh.vertices.size());
			for (auto& v : mesh.vertices)
			{
				math::vec3 local{ v.x * scale.x, v.y * scale.y, v.z * scale.z };
				math::vec3 world =
					cf.right() * local.x +
					cf.up() * local.y +
					cf.look() * local.z +
					pos;
				outGeometry.vertices.push_back(visual::MeshVertex{ world.x, world.y, world.z });
			}
			for (auto idx : mesh.indices)
				outGeometry.indices.push_back(baseIndex + idx);

			any = true;
		}

		return any;
	}
}
