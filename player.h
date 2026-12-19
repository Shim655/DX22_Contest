/*
* +-------------------------------------+
* File   : [player.h]
* Author : íæùÑå´
* Date   : 2026/12/05
*
*
* ÉvÉåÉCÉÑÅ[
* +-------------------------------------+
*/
#pragma once

#include <DirectXMath.h>

struct Player
{
	DirectX::XMFLOAT3 position;
	DirectX::XMFLOAT3 rotation;
	DirectX::XMFLOAT3 size;
	DirectX::XMFLOAT3 velocity;
};

void PlayerInitialize(void);
void PlayerFinalize(void);
void PlayerUpdate(void);
void PlayerDraw(void);

const Player& GetPlayer(void);