/*
* +-------------------------------------+
* File   : [pointLight.cpp]
* Author : 沈揆賢
* Date   : 2026/12/08
*
*
* ポイントライト管理
* +-------------------------------------+
*/
#include "pointLight.h"

static PointLights_ConstantBuffer g_pointLight;

void PointLightInitialize(void)
{
	g_pointLight.lightCount = 0;
}


const PointLights_ConstantBuffer& GetPointLightConstantBuffer(void)
{
	return g_pointLight;
}

int CreatePointLight(const PointLight& pointLight)
{
	if (g_pointLight.lightCount >= MAX_POINT_LIGHT)
	{
		return -1;
	}

	const int id = g_pointLight.lightCount;
	g_pointLight.pointLights[id].position = pointLight.position;
	g_pointLight.pointLights[id].intensity = pointLight.intensity;
	g_pointLight.pointLights[id].range = pointLight.range;
	g_pointLight.pointLights[id].color = pointLight.color;

	g_pointLight.lightCount++;
	return id;
}

void PointLight_SetPosition(int id, DirectX::XMFLOAT3 position)
{
	if (id < 0 || id >= MAX_POINT_LIGHT)
	{
		return;
	}

	g_pointLight.pointLights[id].position = position;
}