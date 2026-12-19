/*
* +-------------------------------------+
* File   : [editPlayer.h]
* Author : Shim KyuHyun
* Date   : 2026/12/18
*
*
* エディタープレイヤー
*
* +-------------------------------------+
*/
#pragma once
#include <DirectXMath.h>

struct EditPlayer
{
	DirectX::XMFLOAT3 position;
	DirectX::XMFLOAT3 rotation;
};

void Edit_PlayerInitialize(void);
void Edit_PlayerFinalize(void);
void Edit_PlayerUpdate(void);
void Edit_PlayerDraw(void);

const EditPlayer& GetEditPlayer(void);
