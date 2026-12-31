/*
* +-------------------------------------+
* File   : [Particle.cpp]
* Author : Shim KyuHyun
* Date   : 2026/12/28
*
*
* 一個のパーティクルが持つ情報
*
* +-------------------------------------+
*/
#include "Particle.h"
using namespace DirectX;

void Particle::Update(float deltaTime)
{
	m_lifeTime -= 1.0f * deltaTime;

	//XMFLOAT3 velocity = { 0.0f,1.0f,0.0f };
	//m_position.y += velocity.y * deltaTime;
}
