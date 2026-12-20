#pragma once
struct ImDrawList;
struct ImVec2;
struct ID3D11Device;
struct ID3D11DeviceContext;
namespace thenwefuckin::blur
{
	// Must be called once the overlay's D3D11 device/context are available.
	void Init(ID3D11Device* device, ID3D11DeviceContext* ctx);
	void Shutdown();
	// Matches Menu::OverlayBlurDrawFn signature: captures the target game window,
	// downsamples + box-blurs it with D3D11, and draws it as the menu backdrop.
	void Draw(ImDrawList* dl, ImVec2 p0, ImVec2 p1, float strength);
}
