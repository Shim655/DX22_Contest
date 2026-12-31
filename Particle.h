/*
* +-------------------------------------+
* File   : [Particle.h]
* Author : Shim KyuHyun
* Date   : 2026/12/28
*
*
* 一個のパーティクルが持つ情報
*
* +-------------------------------------+
*/
#pragma once
#include <DirectXMath.h>

class Particle
{
public:
	Particle() = default;
	~Particle() = default;

	void Update(float deltaTime);

	void SetPosition(DirectX::XMFLOAT3 position)
	{
		m_position = position;
	}
	void SetOffset(DirectX::XMFLOAT3 offset)
	{
		m_offset = offset;
	}
	void SetVelocity(DirectX::XMFLOAT3 velocity)
	{
		m_velocity = velocity;
	}
	void SetLifeTime(float lifeTime)
	{
		m_lifeTime = lifeTime;
	}

	DirectX::XMFLOAT3 GetPosition(void) const
	{
		return m_position;
	}
	DirectX::XMFLOAT3 GetOffset(void) const
	{
		return m_offset;
	}
	DirectX::XMFLOAT3 GetVelocity(void) const
	{
		return m_velocity;
	}
	DirectX::XMFLOAT4 GetColor(void) const
	{
		return m_color;
	}
	float GetLifeTime(void) const
	{
		return m_lifeTime;
	}

private:
	DirectX::XMFLOAT3 m_position{ 0.0f,0.0f,0.0f };
	DirectX::XMFLOAT3 m_offset{ 0.0f,0.0f,0.0f };
	DirectX::XMFLOAT3 m_velocity{ 0.0f,0.0f,0.0f };
	DirectX::XMFLOAT4 m_color{ 1.0f,1.0f,1.0f,1.0f };
	float m_lifeTime{ 0.0f };
	float m_scale{ 1.0f };
};
