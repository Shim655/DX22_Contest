/*
* +-------------------------------------+
* File   : [texture.cpp]
* Author : 沈揆賢
* Date   : 2026/10/10
*
*
* テクスチャ管理
* +-------------------------------------+
*/
#include <cassert>
#include <string>
#include "texture.h"
#include "directX11.h"
#include "WICTextureLoader11.h"
using namespace DirectX;

// 管理できるテクスチャの最大数
static constexpr int TEXTURE_MAX = 1024;

// 1つのテクスチャが持つ情報
struct Texture
{
	std::wstring fileName{};	// ファイル名（重複チェック用）
	unsigned int width;		// 幅
	unsigned int height;	// 高さ
	ID3D11Resource* texture = nullptr;	// テクスチャリソース
	ID3D11ShaderResourceView* textureView = nullptr;	 // シェーダーリソースビュー
};

// テクスチャ管理用の配列
//static Texture g_textures[TEXTURE_MAX];
static Texture* g_pTextures[TEXTURE_MAX]{ nullptr };

// デバイスとコンテキストの保存用ポインタ
static ID3D11Device* g_device = nullptr;
static ID3D11DeviceContext* g_context = nullptr;

void InitializeTexture()
{
	// デバイスとデバイスコンテキストを保存
	g_device = DirectXGetDevice();
	g_context = DirectXGetDeviceContext();

	assert(g_device && g_context);
}

void FinalizeTexture()
{
	ReleaseAllTexture();
}

int LoadTexture(const wchar_t* fileName, bool mipMap)
{
	if (!g_device || !g_context)
	{
		return TEXTURE_INVALID_ID;
	}
	if (!fileName || fileName[0] == L'\0')
	{
		return TEXTURE_INVALID_ID;
	}
	// すでに読み込まれているファイルかチェック
	for (int id = 0;id < TEXTURE_MAX; id++)
	{
		if (g_pTextures[id] == nullptr)
		{
			continue;
		}

		if (g_pTextures[id]->fileName == fileName)
		{
			return id;
		}
	}
	// 新しく読み込む処理
	for (int id = 0;id < TEXTURE_MAX; id++)
	{
		// 空いている場所を探す
		if (g_pTextures[id])
		{
			continue;
		}

		g_pTextures[id] = new Texture;

		// ミップマップの有無で読み込み関数を分ける
		HRESULT hr;
		if (mipMap)
		{
			hr = CreateWICTextureFromFile(g_device, g_context, fileName,
				&g_pTextures[id]->texture, &g_pTextures[id]->textureView);
		}
		else
		{
			hr = CreateWICTextureFromFile(g_device, fileName,
				&g_pTextures[id]->texture, &g_pTextures[id]->textureView);
		}
		if (FAILED(hr))
		{
			MessageBoxW(nullptr, L"テクスチャの読み込みに失敗しました", fileName, MB_OK | MB_ICONERROR);
			break;
		}

		// 画像のサイズ（幅と高さ）を取得して保存
		ID3D11Texture2D* texture = (ID3D11Texture2D*)g_pTextures[id]->texture;
		D3D11_TEXTURE2D_DESC t2desc;
		texture->GetDesc(&t2desc);
		g_pTextures[id]->width = t2desc.Width;
		g_pTextures[id]->height = t2desc.Height;
		g_pTextures[id]->fileName = fileName;

		// 登録したID（配列のインデックス）を返す
		return id;
	}

	return TEXTURE_INVALID_ID;
}

void SetTexture(int textureId)
{
	assert(textureId >= 0 && textureId < TEXTURE_MAX);

	g_context->PSSetShaderResources(0, 1, &g_pTextures[textureId]->textureView);
}

void ReleaseTexture(int textureId)
{
	assert(textureId >= 0 && textureId < TEXTURE_MAX);

	if (g_pTextures[textureId] == nullptr)
	{
		return;
	}

	if (g_pTextures[textureId]->texture)
	{
		g_pTextures[textureId]->texture->Release();
		g_pTextures[textureId]->texture = nullptr;
	}
	if (g_pTextures[textureId]->textureView)
	{
		g_pTextures[textureId]->textureView->Release();
		g_pTextures[textureId]->textureView = nullptr;
	}
	g_pTextures[textureId]->fileName.clear();
	g_pTextures[textureId]->width = 0;
	g_pTextures[textureId]->height = 0;

	delete g_pTextures[textureId];
	g_pTextures[textureId] = nullptr;
}

void ReleaseAllTexture()
{
	for (int textureId = 0;textureId < TEXTURE_MAX;textureId++)
	{
		ReleaseTexture(textureId);
	}
}