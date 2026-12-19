/*
* +-------------------------------------+
* File   : [sprite.cpp]
* Author : 沈揆賢
* Date   : 2026/10/10
*
*
* ポリゴン描画
*
* +-------------------------------------+
*/
#include "sprite.h"
#include "directX11.h"
#include "shader.h"
#include "texture.h"
#include "camera.h"
#include "color.h"
using namespace DirectX;

static constexpr unsigned int NUM_VERTEX = 4;

static ID3D11Buffer* g_pVertexBuffer = nullptr;//頂点バッファ

void InitSprite(void)
{
	// 頂点バッファ⽣成
	D3D11_BUFFER_DESC bd{};
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = sizeof(VERTEX_3D) * NUM_VERTEX;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	DirectXGetDevice()->CreateBuffer(&bd, NULL, &g_pVertexBuffer);
}

void UninitSprite(void)
{
	if (g_pVertexBuffer)
	{
		g_pVertexBuffer->Release();
		g_pVertexBuffer = nullptr;
	}
}

void DrawSprite(XMFLOAT2 position, XMFLOAT2 size, float rotation, int textureID, XMFLOAT4 color)
{
	//テクスチャ設定
	SetTexture(textureID);
	Shader_SetColor(color);

	//頂点設定
	// 頂点バッファをロックする 
	D3D11_MAPPED_SUBRESOURCE msr;
	DirectXGetDeviceContext()->Map(g_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

	// 頂点バッファへの仮想ポインタを取得 
	VERTEX_3D* v = (VERTEX_3D*)msr.pData;

	//頂点座標
	v[0].Position = { -0.5f, -0.5f,0.0f };
	v[1].Position = { 0.5f, -0.5f,0.0f };
	v[2].Position = { -0.5f, 0.5f,0.0f };
	v[3].Position = { 0.5f, 0.5f,0.0f };

	//テクスチャ座標
	v[0].TexCoord = { 0.0f ,0.0f };
	v[1].TexCoord = { 1.0f ,0.0f };
	v[2].TexCoord = { 0.0f ,1.0f };
	v[3].TexCoord = { 1.0f ,1.0f };

	v[0].Color = color;
	v[1].Color = color;
	v[2].Color = color;
	v[3].Color = color;

	// 頂点バッファのロックを解除 
	DirectXGetDeviceContext()->Unmap(g_pVertexBuffer, 0);

	//2Dマトリクス設定
	Shader_SetMatrix2D(position, size, rotation);

	// 頂点バッファを描画パイプラインに設定 
	UINT stride = sizeof(VERTEX_3D);
	UINT offset = 0;
	DirectXGetDeviceContext()->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);

	//プリミティブトポロジの設定
	DirectXGetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	// ポリゴン描画命令発⾏ 
	DirectXGetDeviceContext()->Draw(NUM_VERTEX, 0);
}