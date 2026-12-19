/*
* +-------------------------------------+
* File   : [editPlayer.cpp]
* Author : Shim KyuHyun
* Date   : 2026/12/18
*
*
* エディタープレイヤー
*
* +-------------------------------------+
*/
#include "editPlayer.h"
#include "shader.h"
#include "directX11.h"
#include "sprite.h"
#include "color.h"
#include "keyboard.h"
#include "Camera.h"
#include "GameObject.h"
#include "GameWorld.h"
#include "editScene.h"
using namespace DirectX;

static constexpr float DELTA_TIME = 1.0f / 60.0f;
static constexpr float MOVE_SPPED = 5.0f;

static EditPlayer g_player;
static GameObject g_pointer;

void Edit_PlayerInitialize(void)
{
	g_player.position = { 0.0f,2.0f,-2.0f };
	g_player.rotation = { 0.0f,0.0f,0.0f };

	g_pointer.SetPosition({ SCREEN_WIDTH * 0.5f,SCREEN_HEIGHT * 0.5f,0.0f });
	g_pointer.SetSize({ 20.0f,20.0f,0.0f });
	g_pointer.SetTexture(L"Asset\\Ball.png");
}

void Edit_PlayerFinalize(void)
{
}

void Edit_PlayerUpdate(void)
{
	const Camera* camera = GetCamera();
	const XMFLOAT3 forward = camera->GetForwardNormalized();

	//移動
	XMFLOAT3 velocity = { 0.0f,0.0f,0.0f };
	if (Keyboard_IsKeyDown(KK_A))
	{
		velocity.x -= forward.z;
		velocity.z += forward.x;
	}
	if (Keyboard_IsKeyDown(KK_D))
	{
		velocity.x += forward.z;
		velocity.z -= forward.x;
	}
	if (Keyboard_IsKeyDown(KK_W))
	{
		velocity.x += forward.x;
		velocity.z += forward.z;
		velocity.y += forward.y;
	}
	if (Keyboard_IsKeyDown(KK_S))
	{
		velocity.x -= forward.x;
		velocity.z -= forward.z;
	}
	if (Keyboard_IsKeyDown(KK_SPACE))
	{
		velocity.y += 1.0f;
	}

	g_player.position.x += velocity.x * MOVE_SPPED * DELTA_TIME;
	g_player.position.y += velocity.y * MOVE_SPPED * 1.0f * DELTA_TIME;
	g_player.position.z += velocity.z * MOVE_SPPED * DELTA_TIME;


	GameObject* objectHit = GetEditWorld()->RayCasting(camera->GetPosition(), forward);
	if (objectHit)
	{
		g_pointer.SetColor(GetColorCode(COLOR::RED));
	}
	else
	{
		g_pointer.SetColor(GetColorCode(COLOR::WHITE));
	}
}

void Edit_PlayerDraw(void)
{
	const XMFLOAT3 pointerPosition = g_pointer.GetPosition();
	const XMFLOAT3 pointerSize = g_pointer.GetSize();

	DrawSprite({ pointerPosition.x,pointerPosition.y }, { pointerSize.x,pointerSize.y }, 0.0f, g_pointer.GetTextureId(), g_pointer.GetColor());
}

const EditPlayer& GetEditPlayer(void)
{
	return g_player;
}
