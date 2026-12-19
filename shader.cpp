/*==============================================================================

   シェーダー [shader.cpp]
														 Author : Youhei Sato
														 Date   : 2025/05/15
--------------------------------------------------------------------------------

==============================================================================*/
#include <d3d11.h>
#include <DirectXMath.h>
using namespace DirectX;
#include "directX11.h"
#include "debug_ostream.h"
#include <fstream>
#include "shader.h"
#include "Camera.h"

struct ColorBuffer
{
	XMFLOAT4 color;
};

static ID3D11VertexShader* g_pVertexShader = nullptr;
static ID3D11InputLayout* g_pInputLayout = nullptr;
static ID3D11Buffer* g_pVSConstantBuffer = nullptr;
static ID3D11Buffer* g_pPSConstantBuffer = nullptr;
static ID3D11Buffer* g_pPointLightBuffer = nullptr;
static ID3D11Buffer* g_pColorBuffer = nullptr;
static ID3D11PixelShader* g_pPixelShader = nullptr;
static ID3D11SamplerState* g_SamplerState = nullptr;////////////////////////////////////////////////

// 注意！初期化で外部から設定されるもの。Release不要。
static ID3D11Device* g_pDevice = nullptr;
static ID3D11DeviceContext* g_pContext = nullptr;


bool Shader_Initialize(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	HRESULT hr; // 戻り値格納用

	// デバイスとデバイスコンテキストのチェック
	if (!pDevice || !pContext) {
		hal::dout << "Shader_Initialize() : 与えられたデバイスかコンテキストが不正です" << std::endl;
		return false;
	}

	// デバイスとデバイスコンテキストの保存
	g_pDevice = pDevice;
	g_pContext = pContext;


	// 事前コンパイル済み頂点シェーダーの読み込み
	std::ifstream ifs_vs("shaderVertex3D.cso", std::ios::binary);

	if (!ifs_vs) {
		MessageBox(nullptr, "頂点シェーダーの読み込みに失敗しました\n\nshaderVertex2D.cso", "エラー", MB_OK);
		return false;
	}

	// ファイルサイズを取得
	ifs_vs.seekg(0, std::ios::end); // ファイルポインタを末尾に移動
	std::streamsize filesize = ifs_vs.tellg(); // ファイルポインタの位置を取得（つまりファイルサイズ）
	ifs_vs.seekg(0, std::ios::beg); // ファイルポインタを先頭に戻す

	// バイナリデータを格納するためのバッファを確保
	unsigned char* vsbinary_pointer = new unsigned char[filesize];

	ifs_vs.read((char*)vsbinary_pointer, filesize); // バイナリデータを読み込む
	ifs_vs.close(); // ファイルを閉じる

	// 頂点シェーダーの作成
	hr = g_pDevice->CreateVertexShader(vsbinary_pointer, filesize, nullptr, &g_pVertexShader);

	if (FAILED(hr)) {
		hal::dout << "Shader_Initialize() : 頂点シェーダーの作成に失敗しました" << std::endl;
		delete[] vsbinary_pointer; // メモリリークしないようにバイナリデータのバッファを解放
		return false;
	}


	// 頂点レイアウトの定義
	D3D11_INPUT_ELEMENT_DESC layout[] = {
		{ "POSITION",	0, DXGI_FORMAT_R32G32B32_FLOAT,		0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "NORMAL",		0, DXGI_FORMAT_R32G32B32_FLOAT,		0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD",	0, DXGI_FORMAT_R32G32_FLOAT,		0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR",		0, DXGI_FORMAT_R32G32B32A32_FLOAT,	0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

	UINT num_elements = ARRAYSIZE(layout); // 配列の要素数を取得

	// 頂点レイアウトの作成
	hr = g_pDevice->CreateInputLayout(layout, num_elements, vsbinary_pointer, filesize, &g_pInputLayout);

	delete[] vsbinary_pointer; // バイナリデータのバッファを解放

	if (FAILED(hr)) {
		hal::dout << "Shader_Initialize() : 頂点レイアウトの作成に失敗しました" << std::endl;
		return false;
	}


	// 頂点シェーダー用定数バッファの作成
	D3D11_BUFFER_DESC buffer_desc{};
	buffer_desc.ByteWidth = sizeof(Matrix); // バッファのサイズ
	buffer_desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER; // バインドフラグ

	g_pDevice->CreateBuffer(&buffer_desc, nullptr, &g_pVSConstantBuffer);


	// 事前コンパイル済みピクセルシェーダーの読み込み
	std::ifstream ifs_ps("shaderPixel3D.cso", std::ios::binary);
	if (!ifs_ps) {
		MessageBox(nullptr, "ピクセルシェーダーの読み込みに失敗しました\n\nshaderPixel2D.cso", "エラー", MB_OK);
		return false;
	}

	ifs_ps.seekg(0, std::ios::end);
	filesize = ifs_ps.tellg();
	ifs_ps.seekg(0, std::ios::beg);

	unsigned char* psbinary_pointer = new unsigned char[filesize];
	ifs_ps.read((char*)psbinary_pointer, filesize);
	ifs_ps.close();

	// ピクセルシェーダーの作成
	hr = g_pDevice->CreatePixelShader(psbinary_pointer, filesize, nullptr, &g_pPixelShader);

	delete[] psbinary_pointer; // バイナリデータのバッファを解放

	if (FAILED(hr)) {
		hal::dout << "Shader_Initialize() : ピクセルシェーダーの作成に失敗しました" << std::endl;
		return false;
	}

	// Pixelシェーダー用定数バッファの作成
	//D3D11_BUFFER_DESC buffer_desc{};
	buffer_desc.ByteWidth = sizeof(LIGHT); // バッファのサイズ
	buffer_desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER; // バインドフラグ
	g_pDevice->CreateBuffer(&buffer_desc, nullptr, &g_pPSConstantBuffer);

	//PointLightの定数バッファの作成
	buffer_desc.ByteWidth = sizeof(PointLights_ConstantBuffer); // バッファのサイズ
	buffer_desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER; // バインドフラグ
	g_pDevice->CreateBuffer(&buffer_desc, nullptr, &g_pPointLightBuffer);

	buffer_desc.ByteWidth = sizeof(ColorBuffer); // バッファのサイズ
	buffer_desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER; // バインドフラグ
	DirectXGetDevice()->CreateBuffer(&buffer_desc, nullptr, &g_pColorBuffer);

	// サンプラーステート設定
	D3D11_SAMPLER_DESC samplerDesc = {};
	samplerDesc.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_MIP_LINEAR;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.MipLODBias = 0;
	samplerDesc.MaxAnisotropy = 16;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
	samplerDesc.MinLOD = 0;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

	ID3D11SamplerState* samplerState;
	g_pDevice->CreateSamplerState(&samplerDesc, &g_SamplerState);

	g_pContext->PSSetSamplers(0, 1, &g_SamplerState);

	return true;
}

void Shader_Finalize()
{
	SAFE_RELEASE(g_SamplerState);
	SAFE_RELEASE(g_pPixelShader);
	SAFE_RELEASE(g_pVSConstantBuffer);
	SAFE_RELEASE(g_pPSConstantBuffer);
	SAFE_RELEASE(g_pPointLightBuffer);
	SAFE_RELEASE(g_pColorBuffer);
	SAFE_RELEASE(g_pInputLayout);
	SAFE_RELEASE(g_pVertexShader);
}

void Shader_SetMatrix(const Matrix& matrix)
{
	// 定数バッファ格納用行列の構造体を定義
	XMFLOAT4X4 transpose[2];

	// 行列を転置して定数バッファ格納用行列に変換
	XMStoreFloat4x4(&transpose[0], XMMatrixTranspose(matrix.World));
	XMStoreFloat4x4(&transpose[1], XMMatrixTranspose(matrix.WVP));

	// 定数バッファに行列をセット
	g_pContext->UpdateSubresource(g_pVSConstantBuffer, 0, nullptr, transpose, 0, 0);
}

void Shader_SetMatrix3D(const XMFLOAT3& position, const XMFLOAT3& rotation, const XMFLOAT3& scale)
{
	const Camera* camera = GetCamera();
	const XMMATRIX view = camera->GetView();
	const XMMATRIX projection = camera->GetProjection();

	const XMMATRIX translationMatrix = XMMatrixTranslation(position.x, position.y, position.z);
	const XMMATRIX rotationMatrix = XMMatrixRotationRollPitchYaw(rotation.x, rotation.y, rotation.z);
	const XMMATRIX scaleMatrix = XMMatrixScaling(scale.x, scale.y, scale.z);
	const XMMATRIX world = scaleMatrix * rotationMatrix * translationMatrix;

	Matrix matrix;
	matrix.World = world;
	matrix.WVP = world * view * projection;

	Shader_SetMatrix(matrix);
}

void Shader_SetMatrix2D(XMFLOAT2 position, XMFLOAT2 size, float rotation)
{
	const XMMATRIX scaleMatrix = XMMatrixScaling(size.x, size.y, 1.0f);
	const XMMATRIX rotationMatrix = XMMatrixRotationZ(rotation);
	const XMMATRIX translationMatrix = XMMatrixTranslation(position.x, position.y, 0.0f);
	const XMMATRIX world = scaleMatrix * rotationMatrix * translationMatrix;
	const XMMATRIX view = XMMatrixIdentity();
	const XMMATRIX projection = XMMatrixOrthographicOffCenterLH(0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, 0.0f, 0.0f, 100.0f);

	Matrix matrix;
	matrix.World = world;
	matrix.WVP = world * view * projection;

	Shader_SetMatrix(matrix);
}

void Shader_SetLight(const LIGHT& light)
{
	g_pContext->UpdateSubresource(g_pPSConstantBuffer, 0, nullptr, &light, 0, 0);
}

void Shader_SetLight(bool onOff)
{
	LIGHT light;
	light.LightEnable = onOff;
	light.LightDirection = { 0.0f,0.0f,0.0f };
	g_pContext->UpdateSubresource(g_pPSConstantBuffer, 0, nullptr, &light, 0, 0);
}

void Shader_SetPointLights(const PointLights_ConstantBuffer& pointLight)
{
	g_pContext->UpdateSubresource(g_pPointLightBuffer, 0, nullptr, &pointLight, 0, 0);
}

void Shader_SetColor(DirectX::XMFLOAT4 color)
{
	ColorBuffer colorBuffer{ color };
	g_pContext->UpdateSubresource(g_pColorBuffer, 0, nullptr, &colorBuffer, 0, 0);
}

void Shader_Begin()
{
	// 頂点シェーダーとピクセルシェーダーを描画パイプラインに設定
	g_pContext->VSSetShader(g_pVertexShader, nullptr, 0);
	g_pContext->PSSetShader(g_pPixelShader, nullptr, 0);

	// 頂点レイアウトを描画パイプラインに設定
	g_pContext->IASetInputLayout(g_pInputLayout);

	// 定数バッファを描画パイプラインに設定
	g_pContext->VSSetConstantBuffers(0, 1, &g_pVSConstantBuffer);
	g_pContext->PSSetConstantBuffers(0, 1, &g_pPSConstantBuffer);
	g_pContext->PSSetConstantBuffers(1, 1, &g_pPointLightBuffer);
	g_pContext->PSSetConstantBuffers(2, 1, &g_pColorBuffer);
}

void ResetShader(void)
{
	g_pContext->IASetInputLayout(g_pInputLayout);
	g_pContext->VSSetShader(g_pVertexShader, NULL, 0);
	g_pContext->PSSetShader(g_pPixelShader, NULL, 0);
	g_pContext->VSSetConstantBuffers(0, 1, &g_pVSConstantBuffer);
	g_pContext->PSSetConstantBuffers(0, 1, &g_pPSConstantBuffer);
	g_pContext->PSSetConstantBuffers(1, 1, &g_pPointLightBuffer);
	g_pContext->PSSetSamplers(0, 1, &g_SamplerState);
}