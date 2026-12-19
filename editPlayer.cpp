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
#include "model.h"
#include "color.h"
#include "keyboard.h"
#include "mouse.h"
#include "Camera.h"
#include "GameObject.h"
#include "GameWorld.h"
#include "editScene.h"
#include "Block.h"
using namespace DirectX;

static constexpr float DELTA_TIME = 1.0f / 60.0f;
static constexpr float MOVE_SPPED = 5.0f;

static EditPlayer g_player;
static GameObject g_pointer;
static GameObject* g_objectSetting{ nullptr };
static bool g_enableObject{ false };

void Edit_PlayerInitialize(void)
{
	g_player.position = { 0.0f,2.0f,-2.0f };
	g_player.rotation = { 0.0f,0.0f,0.0f };

	g_pointer.SetPosition({ SCREEN_WIDTH * 0.5f,SCREEN_HEIGHT * 0.5f,0.0f });
	g_pointer.SetSize({ 20.0f,20.0f,0.0f });
	g_pointer.SetTexture(L"Asset\\Ball.png");

	g_enableObject = false;
}

void Edit_PlayerFinalize(void)
{
	if (g_objectSetting)
	{
		delete g_objectSetting;
		g_objectSetting = nullptr;
	}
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

	XMFLOAT3 hitNormal = { 0.0f,0.0f,0.0f };
	GameObject* objectHit = GetEditWorld()->RayCasting(camera->GetPosition(), forward, hitNormal);
	if (objectHit)
	{
		g_pointer.SetColor(GetColorCode(COLOR::RED));
		g_enableObject = true;

		if (g_objectSetting)
		{
			const XMFLOAT3 objectHitPos = objectHit->GetPosition();
			g_objectSetting->SetPosition({ objectHitPos.x + hitNormal.x,objectHitPos.y + hitNormal.y ,objectHitPos.z + hitNormal.z });

			if (GetMouseState(MOUSE::BUTTON_LEFT_UP))
			{
				GetEditWorld()->CreateObject(g_objectSetting->GetTag(), g_objectSetting->GetPosition(), g_objectSetting->GetRotation(), g_objectSetting->GetSize());
			}
		}
		else
		{
			if (GetMouseState(MOUSE::BUTTON_MIDDLE_UP))
			{
				objectHit->Destroy();
			}
		}
	}
	else
	{
		g_pointer.SetColor(GetColorCode(COLOR::WHITE));
		g_enableObject = false;
	}

	if (Keyboard_IsKeyTrigger(KK_D1))
	{
		if (g_objectSetting == nullptr)
		{
			g_objectSetting = new Block(TAG::WALL, { 0.0f,0.0f,0.0f }, { 0.0f,0.0f,0.0f }, { 1.0f,1.0f,1.0f });
			g_objectSetting->Initialize();
		}
	}
	if (Keyboard_IsKeyTrigger(KK_DELETE))
	{
		if (g_objectSetting)
		{
			delete g_objectSetting;
			g_objectSetting = nullptr;
		}
	}
}

void Edit_PlayerDraw(void)
{
	const XMFLOAT3 pointerPosition = g_pointer.GetPosition();
	const XMFLOAT3 pointerSize = g_pointer.GetSize();

	DrawSprite({ pointerPosition.x,pointerPosition.y }, { pointerSize.x,pointerSize.y }, 0.0f, g_pointer.GetTextureId(), g_pointer.GetColor());

	if (g_enableObject && g_objectSetting)
	{
		Shader_SetMatrix3D(g_objectSetting->GetPosition(), g_objectSetting->GetRotation(), g_objectSetting->GetSize());
		DrawModel3D(g_objectSetting->GetModelId(), GetColorCode(COLOR::WHITE, 0.5f));
	}
}

const EditPlayer& GetEditPlayer(void)
{
	return g_player;
}
