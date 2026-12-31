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
#include "Camera.h"
#include "color.h"
using namespace DirectX;

static constexpr unsigned int NUM_VERTEX = 4;

static ID3D11Buffer* g_pVertexBuffer2D = nullptr;
static ID3D11Buffer* g_pVertexBuffer3D = nullptr;

void InitSprite(void)
{
	// 頂点バッファ⽣成
	D3D11_BUFFER_DESC bd{};
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = sizeof(VERTEX_3D) * NUM_VERTEX;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	DirectXGetDevice()->CreateBuffer(&bd, NULL, &g_pVertexBuffer2D);
	DirectXGetDevice()->CreateBuffer(&bd, NULL, &g_pVertexBuffer3D);

	//頂点設定
	// 2D
	{
		// 頂点バッファをロックする 
		D3D11_MAPPED_SUBRESOURCE msr;
		DirectXGetDeviceContext()->Map(g_pVertexBuffer2D, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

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

		v[0].Color = { 1.0f,1.0f,1.0f,1.0f };
		v[1].Color = { 1.0f,1.0f,1.0f,1.0f };
		v[2].Color = { 1.0f,1.0f,1.0f,1.0f };
		v[3].Color = { 1.0f,1.0f,1.0f,1.0f };

		// 頂点バッファのロックを解除 
		DirectXGetDeviceContext()->Unmap(g_pVertexBuffer2D, 0);
	}

	//3D
	{
		// 頂点バッファをロックする 
		D3D11_MAPPED_SUBRESOURCE msr;
		DirectXGetDeviceContext()->Map(g_pVertexBuffer3D, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

		// 頂点バッファへの仮想ポインタを取得 
		VERTEX_3D* v = (VERTEX_3D*)msr.pData;

		//頂点座標
		v[0].Position = { -0.5f, 0.5f,0.0f };
		v[1].Position = { 0.5f, 0.5f,0.0f };
		v[2].Position = { -0.5f, -0.5f,0.0f };
		v[3].Position = { 0.5f, -0.5f,0.0f };

		//テクスチャ座標
		v[0].TexCoord = { 0.0f ,0.0f };
		v[1].TexCoord = { 1.0f ,0.0f };
		v[2].TexCoord = { 0.0f ,1.0f };
		v[3].TexCoord = { 1.0f ,1.0f };

		v[0].Color = { 1.0f,1.0f,1.0f,1.0f };
		v[1].Color = { 1.0f,1.0f,1.0f,1.0f };
		v[2].Color = { 1.0f,1.0f,1.0f,1.0f };
		v[3].Color = { 1.0f,1.0f,1.0f,1.0f };

		// 頂点バッファのロックを解除 
		DirectXGetDeviceContext()->Unmap(g_pVertexBuffer3D, 0);
	}
}

void UninitSprite(void)
{
	if (g_pVertexBuffer2D)
	{
		g_pVertexBuffer2D->Release();
		g_pVertexBuffer2D = nullptr;
	}
	if (g_pVertexBuffer3D)
	{
		g_pVertexBuffer3D->Release();
		g_pVertexBuffer3D = nullptr;
	}
}

void DrawSprite(XMFLOAT2 position, XMFLOAT2 size, float rotation, int textureID, XMFLOAT4 color)
{
	//テクスチャ設定
	SetTexture(textureID);
	Shader_SetColor(color);

	//2Dマトリクス設定
	Shader_SetMatrix2D(position, size, rotation);

	// 頂点バッファを描画パイプラインに設定 
	UINT stride = sizeof(VERTEX_3D);
	UINT offset = 0;
	DirectXGetDeviceContext()->IASetVertexBuffers(0, 1, &g_pVertexBuffer2D, &stride, &offset);

	//プリミティブトポロジの設定
	DirectXGetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	// ポリゴン描画命令発⾏ 
	DirectXGetDeviceContext()->Draw(NUM_VERTEX, 0);
}

void DrawSpriteBilBoard(XMFLOAT3 position, XMFLOAT2 size, int textureID, XMFLOAT4 color)
{
	//テクスチャ設定
	SetTexture(textureID);
	Shader_SetColor(color);	

	//マトリクス設定
	//ビルボード
	const Camera* camera = GetCamera();
	const XMMATRIX view = camera->GetView();
	const XMMATRIX projection = camera->GetProjection();
	XMMATRIX invView = XMMatrixInverse(nullptr, view);
	//移動成分を0にする
	invView.r[3].m128_f32[0] = 0.0f;
	invView.r[3].m128_f32[1] = 0.0f;
	invView.r[3].m128_f32[2] = 0.0f;

	const XMMATRIX translationMatrix = XMMatrixTranslation(position.x, position.y, position.z);
	const XMMATRIX scaleMatrix = XMMatrixScaling(size.x, size.y, 0.0f);
	const XMMATRIX world = scaleMatrix * invView * translationMatrix;

	Matrix matrix;
	matrix.World = world;
	matrix.WVP = world * view * projection;

	Shader_SetMatrix(matrix);

	// 頂点バッファを描画パイプラインに設定 
	UINT stride = sizeof(VERTEX_3D);
	UINT offset = 0;
	DirectXGetDeviceContext()->IASetVertexBuffers(0, 1, &g_pVertexBuffer3D, &stride, &offset);

	//プリミティブトポロジの設定
	DirectXGetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	// ポリゴン描画命令発⾏ 
	DirectXGetDeviceContext()->Draw(NUM_VERTEX, 0);
}