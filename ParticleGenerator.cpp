/*
* +-------------------------------------+
* File   : [ParticleGenerator.cpp]
* Author : Shim KyuHyun
* Date   : 2026/12/28
*
*
* パーティクルを生成する
*
* +-------------------------------------+
*/
#include "ParticleGenerator.h"
#include "texture.h"
#include "directX11.h"
#include "shader.h"
#include "sprite.h"
#include "randomManager.h"
#include "color.h"
using namespace DirectX;

ParticleGenerator::ParticleGenerator(DirectX::XMFLOAT3 position)
	: m_position{ position }
{
	m_frameCount = 0;
}

ParticleGenerator::~ParticleGenerator() = default;

void ParticleGenerator::Initialize(void)
{
	m_frameCount = 0;
}

void ParticleGenerator::Update(void)
{
	for (Particle& particle : m_particles)
	{
		if (particle.GetLifeTime() <= 0.0f)
		{
			continue;
		}

		XMFLOAT3 velocity = particle.GetVelocity();
		XMFLOAT3 offset = particle.GetOffset();
		XMFLOAT3 position;
		position.x = m_position.x + offset.x;
		position.y = particle.GetPosition().y + (velocity.y * DELTA_TIME);
		position.z = m_position.z + offset.z;



		particle.SetPosition(position);
		particle.Update(DELTA_TIME);
	}

	if (m_frameCount >= 25)
	{
		m_frameCount = 0;

		for (int i = 0;i < 10;i++)
		{
			for (Particle& particle : m_particles)
			{
				if (particle.GetLifeTime() > 0.0f)
				{
					continue;
				}

				XMFLOAT3 offset;
				offset.x = GetRandom_Normal(m_position.x, 0.1f) - m_position.x;
				offset.y = GetRandom_Range(-0.5f, 0.0f);
				offset.z = GetRandom_Normal(m_position.z, 0.1f) - m_position.z;

				XMFLOAT3 velocity = { 0.0f,GetRandom_Range(0.1f,0.3f),0.0f };

				particle.SetOffset(offset);
				particle.SetVelocity(velocity);
				particle.SetPosition(m_position);
				particle.SetLifeTime(GetRandom_Normal(PARTICLE_LIFE_TIME, 0.2f));
				break;
			}
		}
	}

	m_frameCount++;
}

void ParticleGenerator::Draw(void) const
{
	Shader_SetLight(false);
	DirectXSetDepthEnable(false);
	DirectXSetBlendAdd(true);

	for (const Particle& particle : m_particles)
	{
		const float lifeTime = particle.GetLifeTime();

		if (lifeTime <= 0.0f)
		{
			continue;
		}

		XMFLOAT4 color = GetColorCode(COLOR::WHITE);
		if (lifeTime <= PARTICLE_LIFE_TIME - 3.0f)
		{
			color = GetColorCode(COLOR::RED);
		}
		else if (lifeTime <= PARTICLE_LIFE_TIME - 0.5f)
		{
			color = GetColorCode(COLOR::ORANGE);
		}
		color.w = lifeTime / PARTICLE_LIFE_TIME;


		DrawSpriteBilBoard(particle.GetPosition(), { 0.5f,0.5f }, m_textureId, color);
	}

	DirectXSetBlendAdd(false);
	DirectXSetDepthEnable(true);
	Shader_SetLight(true);
}

void ParticleGenerator::SetParticleTexture(const wchar_t* fileName)
{
	m_textureId = LoadTexture(fileName);
}
