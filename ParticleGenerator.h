/*
* +-------------------------------------+
* File   : [ParticleGenerator.h]
* Author : Shim KyuHyun
* Date   : 2026/12/28
*
*
* パーティクルを生成する
*
* +-------------------------------------+
*/
#pragma once
#include <DirectXMath.h>
#include "Particle.h"

class ParticleGenerator
{
public:
	ParticleGenerator() = default;
	ParticleGenerator(DirectX::XMFLOAT3 position);
	~ParticleGenerator();

	void Initialize(void);
	void Update(void);
	void Draw(void) const;

	void SetPosition(DirectX::XMFLOAT3 position)
	{
		m_position = position;
	}
	void SetParticleTexture(const wchar_t* fileName);


private:
	static constexpr int MAX_PARTICLE = 100;
	static constexpr float DELTA_TIME = 1.0f / 60.0f;
	static constexpr float PARTICLE_LIFE_TIME = 5.0f;

	DirectX::XMFLOAT3 m_position{ 0.0f,0.0f,0.0f };
	int m_textureId{ -1 };
	int m_frameCount{ 0 };

	Particle m_particles[MAX_PARTICLE]{};
};