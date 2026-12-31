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

class Torch : public GameObject
{
public:
	Torch(TAG tag, DirectX::XMFLOAT3 position, DirectX::XMFLOAT3 rotation, DirectX::XMFLOAT3 size);

	void Initialize(void) override;

};