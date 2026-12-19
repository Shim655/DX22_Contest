/*
* +-------------------------------------+
* File   : [pointLight.h]
* Author : 沈揆賢
* Date   : 2026/12/08
*
*
* ポイントライト管理
* +-------------------------------------+
*/
#pragma once

#include <DirectXMath.h>

constexpr int MAX_POINT_LIGHT = 16;

struct PointLight
{
	DirectX::XMFLOAT3 position{ 0.0f,0.0f,0.0f };
	float intensity{ 1.0f };
	DirectX::XMFLOAT4 color{ 1.0f,1.0f,1.0f,1.0f };
	float range{ 1.0f };
	float dummy[3];
};

struct PointLights_ConstantBuffer
{
	PointLight pointLights[MAX_POINT_LIGHT];
	int lightCount;
	int dummy[3];
};

void PointLightInitialize(void);
const PointLights_ConstantBuffer& GetPointLightConstantBuffer(void);
//作成したライトのidを返す
int CreatePointLight(const PointLight& pointLight);
void PointLight_SetPosition(int id, DirectX::XMFLOAT3 position);

