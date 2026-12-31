/*
* +-------------------------------------+
* File   : [directX11.h]
* Author : Shim KyuHyun
* Date   : 2026/12/04
*
*
* DirectX11の初期化、終了処理を行う
*
* +-------------------------------------+
*/
#pragma once

#include <Windows.h>
#include <d3d11.h>
#include <DirectXMath.h>

#define SAFE_RELEASE(o)      if (o){  (o)->Release(); o = NULL; }
#define SCREEN_WIDTH	(1280)		// ウインドウの幅
#define SCREEN_HEIGHT	(720)		// ウインドウの高さ

void DirectXInitialize(HWND hWnd);
void DirectXFinalize(void);

ID3D11Device* DirectXGetDevice(void);
ID3D11DeviceContext* DirectXGetDeviceContext(void);

void SetRenderTarget(void);

void Clear(void);
void Present(void);

// 頂点構造体
struct VERTEX_3D
{
	DirectX::XMFLOAT3 Position;
	DirectX::XMFLOAT3 Normal;
	DirectX::XMFLOAT2 TexCoord;
	DirectX::XMFLOAT4 Color;
};

void ResetRenderer(void);
void DirectXSetBlendAdd(bool enable);
void DirectXSetDepthEnable(bool enable);
