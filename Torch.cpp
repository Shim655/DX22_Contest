/*
* +-------------------------------------+
* File   : [Torch.cpp]
* Author : íæùÑå´
* Date   : 2026/12/31
*
*
* èºñæ
*
* +-------------------------------------+
*/
#include "Torch.h"
#include "shader.h"
#include "model.h"
#include "pointLight.h"
#include "color.h"

Torch::Torch(TAG tag, DirectX::XMFLOAT3 position, DirectX::XMFLOAT3 rotation, DirectX::XMFLOAT3 size)
	: GameObject(tag, position, rotation, size)
{
	//constexpr float offset = 90.0f * (3.14f / 180.0f);
	//SetRotation({ rotation.x - offset,rotation.y,rotation.z });
	SetSize({ 1.0f,0.8f,1.0f });
}

void Torch::Initialize(void)
{
	m_particleGenerator.SetPosition(GetPosition());
	m_particleGenerator.SetParticleTexture(L"Asset\\smoke.png");

	m_isOn = false;
	m_isPointLightCreated = false;
}

void Torch::Update(void)
{
	if (m_isOn == false)
	{
		return;
	}
	if (m_isPointLightCreated == false)
	{
		PointLight pointLight;
		pointLight.position = GetPosition();
		pointLight.intensity = 1.0f;
		pointLight.range = 5.0f;
		pointLight.color = GetColorCode(COLOR::LIGHT_YELLOW);

		m_pointLightId = CreatePointLight(pointLight);
		m_isPointLightCreated = true;
	}

	m_particleGenerator.Update();
}

void Torch::Draw(void) const
{
	Shader_SetLight(!m_isOn);

	Shader_SetMatrix3D(GetPosition(), GetRotation(), GetSize());
	DrawModel3D(GetModelId(), GetColor());

	if (m_isOn)
	{
		m_particleGenerator.Draw();

	}
}


