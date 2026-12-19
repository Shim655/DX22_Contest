/*
* +-------------------------------------+
* File   : [field.h]
* Author : 沈揆賢
* Date   : 2026/12/05
*
*
* プレイヤーが存在するフィールド
* +-------------------------------------+
*/
#pragma once

#include <DirectXMath.h>

constexpr int FIELD_X = 16;
constexpr int FIELD_Y = 16;
constexpr int MAX_FIELD_BLOCK = FIELD_X * FIELD_Y;

enum class FIELD_BLOCK_TYPE
{
	GROUND,
	WALL,
	COUNT
};

struct FieldBlock
{
	DirectX::XMFLOAT3 position{ 0.0f,0.0f,0.0f };
	FIELD_BLOCK_TYPE type{ FIELD_BLOCK_TYPE::GROUND };
};

void FieldInitialize(void);
void FieldFinalize(void);
void FieldUpdate(void);
void FieldDraw(void);

FieldBlock* GetFieldBlock(unsigned int index);