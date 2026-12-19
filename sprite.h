/*
* +-------------------------------------+
* File   : [sprite.h]
* Author : ’¾„Œ«
* Date   : 2026/10/10
*
*
* ƒ|ƒŠƒSƒ“•`‰æ
*
* +-------------------------------------+
*/
#pragma once
#include <DirectXMath.h>

void InitSprite(void);
void UninitSprite(void);

void DrawSprite(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size, float rotation, int textureID, DirectX::XMFLOAT4 color = { 1.0f,1.0f,1.0f,1.0f });
