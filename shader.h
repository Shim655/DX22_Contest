/*==============================================================================

   シェーダー [shader.h]
														 Author : Youhei Sato
														 Date   : 2025/05/15
--------------------------------------------------------------------------------

==============================================================================*/
#ifndef SHADER_H
#define	SHADER_H

#include <d3d11.h>
#include <DirectXMath.h>
#include "pointLight.h"


struct LIGHT
{
	BOOL LightEnable;
	float Dummy0[3];

	DirectX::XMFLOAT3 LightDirection;
	float Dummy1;
};

struct Matrix
{
	DirectX::XMMATRIX World;
	DirectX::XMMATRIX WVP;
};


bool Shader_Initialize(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
void Shader_Finalize();

void Shader_SetMatrix(const Matrix& matrix);
void Shader_SetMatrix3D(const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT3& rotation, const DirectX::XMFLOAT3& scale);
void Shader_SetMatrix2D(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size, float rotation);
void Shader_SetLight(const LIGHT& light);
void Shader_SetLight(bool onOff);
void Shader_SetPointLights(const PointLights_ConstantBuffer& pointLight);
void Shader_SetColor(DirectX::XMFLOAT4 color);
void Shader_Begin();

void ResetShader(void);

#endif // SHADER_H
