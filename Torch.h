/*
* +-------------------------------------+
* File   : [Torch.h]
* Author : íæùÑå´
* Date   : 2026/12/31
*
*
* èºñæ
* 
* +-------------------------------------+
*/
#pragma once
#include "GameObject.h"
#include "ParticleGenerator.h"

class Torch : public GameObject
{
public:
	Torch(TAG tag, DirectX::XMFLOAT3 position, DirectX::XMFLOAT3 rotation, DirectX::XMFLOAT3 size);

	void Initialize(void) override;
	void Update(void) override;
	void Draw(void) const override;

	void SetOnOff(bool onOff)
	{
		m_isOn = onOff;
	}

private:
	ParticleGenerator m_particleGenerator;
	int m_pointLightId{ -1 };
	bool m_isOn{ false };
	bool m_isPointLightCreated{ false };
};