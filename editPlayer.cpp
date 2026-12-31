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
#include "Torch.h"
using namespace DirectX;

static constexpr float DELTA_TIME = 1.0f / 60.0f;
static constexpr float MOVE_SPPED = 5.0f;

static constexpr int ToInt(TAG tag)
{
	return static_cast<int>(tag);
}
static constexpr float ToRadian(float angle)
{
	return angle * (3.14f / 180.0f);
}
static void DeleteObjectSetting(void);

static EditPlayer g_player;
static GameObject g_pointer;
static GameObject* g_objectSetting{ nullptr };
static bool g_enableObject{ false };
static int g_modelIDs[ToInt(TAG::COUNT)]{ -1 };

void Edit_PlayerInitialize(void)
{
	g_player.position = { 0.0f,2.0f,-2.0f };
	g_player.rotation = { 0.0f,0.0f,0.0f };

	g_pointer.SetPosition({ SCREEN_WIDTH * 0.5f,SCREEN_HEIGHT * 0.5f,0.0f });
	g_pointer.SetSize({ 20.0f,20.0f,0.0f });
	g_pointer.SetTexture(L"Asset\\Ball.png");

	g_modelIDs[ToInt(TAG::WALL)] = LoadModel3D("Asset\\Stone_001.fbx");
	g_modelIDs[ToInt(TAG::TORCH)] = LoadModel3D("Asset\\Torch_002.fbx");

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
			XMFLOAT3 position = { objectHitPos.x + hitNormal.x,objectHitPos.y + hitNormal.y ,objectHitPos.z + hitNormal.z };
			XMFLOAT3 rotation = { 0.0f,0.0f,0.0f };


			if (g_objectSetting->GetTag() == TAG::TORCH)
			{
				constexpr float ANGLE = ToRadian(45.0f);
				constexpr float OFFSET_POSITION = 0.3f;

				if (hitNormal.x > 0.0f)
				{
					rotation.z = -ANGLE;
					position.x -= OFFSET_POSITION;
				}
				else if (hitNormal.x < 0.0f)
				{
					rotation.z = ANGLE;
					position.x += OFFSET_POSITION;
				}
				else if (hitNormal.y > 0.0f)
				{
					position.y -= OFFSET_POSITION;
				}
				else if (hitNormal.y < 0.0f)
				{
					position.y += OFFSET_POSITION;
				}
				else if (hitNormal.z > 0.0f)
				{
					rotation.x = ANGLE;
					position.z -= OFFSET_POSITION;
				}
				else if (hitNormal.z < 0.0f)
				{
					rotation.x = -ANGLE;
					position.z += OFFSET_POSITION;
				}
			}

			g_objectSetting->SetRotation(rotation);
			g_objectSetting->SetPosition(position);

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
		DeleteObjectSetting();
		g_objectSetting = new Block(TAG::WALL, { 0.0f,0.0f,0.0f }, { 0.0f,0.0f,0.0f }, { 1.0f,1.0f,1.0f });
	}
	if (Keyboard_IsKeyTrigger(KK_D2))
	{
		DeleteObjectSetting();
		g_objectSetting = new Torch(TAG::TORCH, { 0.0f,0.0f,0.0f }, { 0.0f,0.0f,0.0f}, {1.0f,1.0f,1.0f});
	}
	if (Keyboard_IsKeyTrigger(KK_DELETE))
	{
		DeleteObjectSetting();
	}
}

void Edit_PlayerDraw(void)
{
	const XMFLOAT3 pointerPosition = g_pointer.GetPosition();
	const XMFLOAT3 pointerSize = g_pointer.GetSize();

	DrawSprite({ pointerPosition.x,pointerPosition.y }, { pointerSize.x,pointerSize.y }, 0.0f, g_pointer.GetTextureId(), g_pointer.GetColor());

	if (g_enableObject && g_objectSetting)
	{
		const TAG tag = g_objectSetting->GetTag();
		Shader_SetMatrix3D(g_objectSetting->GetPosition(), g_objectSetting->GetRotation(), g_objectSetting->GetSize());
		DrawModel3D(g_modelIDs[ToInt(tag)], GetColorCode(COLOR::WHITE, 0.5f));
	}
}

const EditPlayer& GetEditPlayer(void)
{
	return g_player;
}

static void DeleteObjectSetting(void)
{
	if (g_objectSetting)
	{
		delete g_objectSetting;
		g_objectSetting = nullptr;
	}
}

