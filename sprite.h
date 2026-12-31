/*
* +-------------------------------------+
* File   : [sprite.h]
* Author : íæùÑå´
* Date   : 2026/10/10
*
*
* É|ÉäÉSÉìï`âÊ
*
* +-------------------------------------+
*/
#pragma once
#include <DirectXMath.h>

void InitSprite(void);
void UninitSprite(void);

void DrawSprite(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size, float rotation, int textureID, DirectX::XMFLOAT4 color = { 1.0f,1.0f,1.0f,1.0f });
void DrawSpriteBilBoard(DirectX::XMFLOAT3 position, DirectX::XMFLOAT2 size, int textureID, DirectX::XMFLOAT4 color = { 1.0f,1.0f,1.0f,1.0f });


