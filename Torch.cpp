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

Torch::Torch(TAG tag, DirectX::XMFLOAT3 position, DirectX::XMFLOAT3 rotation, DirectX::XMFLOAT3 size)
	: GameObject(tag, position, rotation, size)
{
	//constexpr float offset = 90.0f * (3.14f / 180.0f);
	//SetRotation({ rotation.x - offset,rotation.y,rotation.z });
	//SetSize({ 0.2f,1.0f,0.2f });
}

void Torch::Initialize(void)
{
	
}


