/*
* +-------------------------------------+
* File   : [Block.h]
* Author : Shim KyuHyun
* Date   : 2026/12/19
*
*
* ブロックオブジェクト
*
* +-------------------------------------+
*/
#pragma once
#include "GameObject.h"

class Block : public GameObject
{
public:
	Block(TAG tag, DirectX::XMFLOAT3 position, DirectX::XMFLOAT3 rotation, DirectX::XMFLOAT3 size)
		: GameObject(tag, position, rotation, size)
	{

	}

	void Initialize(void) override;
	void Draw(void) const override;

};