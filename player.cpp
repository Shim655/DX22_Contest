/*
* +-------------------------------------+
* File   : [player.cpp]
* Author : 沈揆賢
* Date   : 2026/12/05
*
*
* プレイヤー
* +-------------------------------------+
*/
#include "player.h"
#include "directX11.h"
#include "shader.h"
#include "model.h"
#include "keyboard.h"
#include "mouse.h"
#include "field.h"
#include "Camera.h"
#include "pointLight.h"
#include "color.h"
#include "gameScene.h"
#include "GameWorld.h"
#include "GameObject.h"
#include "sprite.h"
#include "ParticleGenerator.h"
#include "Torch.h"
using namespace DirectX;

static constexpr float MOVE_SPPED = 0.125f;
static constexpr XMFLOAT3 START_POSITION = { 0.0f,2.0f,0.0f };

struct PlayerTorch
{
	XMFLOAT3 position{ 0.0f,0.0f,0.0f };
	float intensity{ 1.0f };
	float range{ 1.0f };
	int pointLightId{ -1 };
	int modelId{ -1 };
};

static Player g_player;
static PlayerTorch g_torch;
static GameObject g_pointer;
static ParticleGenerator g_particleGenerator;

static void HitCheck(void);
static float NoMinus(float value);
static float ToRadian(float angle);

void PlayerInitialize(void)
{
	g_player.position = START_POSITION;
	g_player.rotation = { 0.0f,0.0f,0.0f };
	g_player.size = { 1.0f,2.0f,2.0f };
	g_player.velocity = { 0.0f,0.0f,0.0f };

	//g_torch.modelId = LoadModel3D("Asset\\ball.fbx");
	g_torch.modelId = LoadModel3D("Asset\\Torch_002.fbx");

	PointLight pointLight;
	pointLight.position = g_player.position;
	pointLight.intensity = 1.5f;
	pointLight.range = 5.0f;
	pointLight.color = GetColorCode(COLOR::LIGHT_YELLOW);
	//pointLight.color = { 1.0f,0.8235,0.5490f,1.0f };
	g_torch.pointLightId = CreatePointLight(pointLight);

	g_pointer.SetPosition({ SCREEN_WIDTH * 0.5f,SCREEN_HEIGHT * 0.5f,0.0f });
	g_pointer.SetSize({ 20.0f,20.0f,0.0f });
	g_pointer.SetTexture(L"Asset\\Ball.png");

	g_particleGenerator.SetParticleTexture(L"Asset\\smoke.png");
	g_particleGenerator.SetPosition({ 0.0f,2.0f,3.0f });
	g_particleGenerator.Initialize();
}

void PlayerFinalize(void)
{

}

void PlayerUpdate(void)
{
	const Camera* camera = GetCamera();
	const XMFLOAT3 forward = camera->GetForwardNormalized();

	//移動
	constexpr float SPEED = 3.0f;
	constexpr float DELTA_TIME = 1.0f / 60.0f;
	if (Keyboard_IsKeyDown(KK_A))
	{
		g_player.velocity.x -= forward.z;
		g_player.velocity.z += forward.x;
	}
	if (Keyboard_IsKeyDown(KK_D))
	{
		g_player.velocity.x += forward.z;
		g_player.velocity.z -= forward.x;
	}
	if (Keyboard_IsKeyDown(KK_W))
	{
		g_player.velocity.x += forward.x;
		g_player.velocity.z += forward.z;
	}
	if (Keyboard_IsKeyDown(KK_S))
	{
		g_player.velocity.x -= forward.x;
		g_player.velocity.z -= forward.z;
	}



	//重力
	g_player.velocity.y += -10.0f * DELTA_TIME;

	g_player.position.x += g_player.velocity.x * SPEED * DELTA_TIME;
	g_player.position.y += g_player.velocity.y * SPEED * DELTA_TIME;
	g_player.position.z += g_player.velocity.z * SPEED * DELTA_TIME;
	g_player.velocity = { 0.0f,0.0f,0.0f };

	GetGameWorld()->PlayerHitCheck(g_player.position, g_player.size);

	if (g_player.position.y < -3.0f)
	{
		g_player.position = START_POSITION;
	}

	//たいまつ
	constexpr float FORWARD_OFFSET = 1.0f;
	constexpr float RIGHT_OFFSET = 0.5f;
	constexpr float DOWN_OFFSET = -0.4f;

	const XMFLOAT3 right = camera->GetRightNormalized();

	g_torch.position = camera->GetPosition();
	g_torch.position.x += forward.x * FORWARD_OFFSET + right.x * RIGHT_OFFSET + VECTOR_UP.x * DOWN_OFFSET;
	g_torch.position.y += forward.y * FORWARD_OFFSET + right.y * RIGHT_OFFSET + VECTOR_UP.y * DOWN_OFFSET;
	g_torch.position.z += forward.z * FORWARD_OFFSET + right.z * RIGHT_OFFSET + VECTOR_UP.z * DOWN_OFFSET;

	PointLight_SetPosition(g_torch.pointLightId, g_torch.position);

	g_particleGenerator.SetPosition(g_torch.position);
	g_particleGenerator.Update();

	//RayCastingでオブジェクトを選択
	XMFLOAT3 hitNormal = { 0.0f,0.0f,0.0f };
	GameObject* objectFound = GetGameWorld()->RayCasting(camera->GetPosition(), camera->GetForwardNormalized(), hitNormal);
	if (objectFound)
	{
		Torch* torch = dynamic_cast<Torch*>(objectFound);
		if (torch)
		{
			g_pointer.SetColor(GetColorCode(COLOR::RED));

			if (GetMouseState(MOUSE::BUTTON_LEFT_UP))
			{
				torch->SetOnOff(true);
			}
		}
		else
		{
			g_pointer.SetColor(GetColorCode(COLOR::WHITE));
		}
	}
}

void PlayerDraw(void)
{
	Shader_SetLight(false);

	XMFLOAT3 cameraRotation = GetCamera()->GetRotation();
	cameraRotation.x = -cameraRotation.x;
	//cameraRotation.y += -10.0f;
	cameraRotation.z = 0.0f;
	//Shader_SetMatrix3D(g_torch.position, { -90.0f,-10.0f,cameraRotation.x }, { 0.2f,0.2f,0.3f });
	Shader_SetMatrix3D(g_torch.position, cameraRotation, { 1.0f,1.0f,1.0f });
	DrawModel3D(g_torch.modelId);

	const XMFLOAT3 pointerPosition = g_pointer.GetPosition();
	const XMFLOAT3 pointerSize = g_pointer.GetSize();
	DrawSprite({ pointerPosition.x,pointerPosition.y }, { pointerSize.x,pointerSize.y }, 0.0f, g_pointer.GetTextureId(), g_pointer.GetColor());

	g_particleGenerator.Draw();

	Shader_SetLight(true);

}

const Player& GetPlayer(void)
{
	return g_player;
}

void HitCheck(void)
{
	constexpr float HALF_BLOCK_SIZE = 0.5f;
	const XMFLOAT3 HALF_PLAYER_SIZE = { g_player.size.x * 0.5f,g_player.size.y * 0.5f,g_player.size.z * 0.5f };

	for (int i = 0;i < MAX_FIELD_BLOCK;i++)
	{
		const FieldBlock* block = GetFieldBlock(i);
		if (block == nullptr)
		{
			continue;
		}

		const float PLAYER_RIGHT = g_player.position.x + HALF_PLAYER_SIZE.x;
		const float PLAYER_LEFT = g_player.position.x - HALF_PLAYER_SIZE.x;
		const float PLAYER_TOP = g_player.position.y + HALF_PLAYER_SIZE.y;
		const float PLAYER_BOTTOM = g_player.position.y - HALF_PLAYER_SIZE.y;
		const float PLAYER_FRONT = g_player.position.z + HALF_PLAYER_SIZE.z;
		const float PLAYER_BACK = g_player.position.z - HALF_PLAYER_SIZE.z;

		const float BLOCK_RIGHT = block->position.x + HALF_BLOCK_SIZE;
		const float BLOCK_LEFT = block->position.x - HALF_BLOCK_SIZE;
		const float BLOCK_TOP = block->position.y + HALF_BLOCK_SIZE;
		const float BLOCK_BOTTOM = block->position.y - HALF_BLOCK_SIZE;
		const float BLOCK_FRONT = block->position.z + HALF_BLOCK_SIZE;
		const float BLOCK_BACK = block->position.z - HALF_BLOCK_SIZE;

		if (PLAYER_TOP > BLOCK_BOTTOM && PLAYER_BOTTOM < BLOCK_TOP &&
			PLAYER_FRONT > BLOCK_BACK && PLAYER_BACK < BLOCK_FRONT &&
			PLAYER_RIGHT > BLOCK_LEFT && PLAYER_LEFT < BLOCK_RIGHT)
		{
			const float overlapX = HALF_BLOCK_SIZE + HALF_PLAYER_SIZE.x - NoMinus(g_player.position.x - block->position.x);
			const float overlapY = HALF_BLOCK_SIZE + HALF_PLAYER_SIZE.y - NoMinus(g_player.position.y - block->position.y);
			const float overlapZ = HALF_BLOCK_SIZE + HALF_PLAYER_SIZE.z - NoMinus(g_player.position.z - block->position.z);

			if (overlapX < overlapY && overlapX < overlapZ)
			{
				//左右
				if (g_player.position.x > block->position.x)
				{
					g_player.position.x += overlapX;
				}
				else
				{
					g_player.position.x -= overlapX;
				}
			}
			else if (overlapZ < overlapX && overlapZ < overlapY)
			{
				//前後
				if (g_player.position.z > block->position.z)
				{
					g_player.position.z += overlapZ;
				}
				else
				{
					g_player.position.z -= overlapZ;
				}
			}
			else
			{
				//地面
				if (g_player.position.y > block->position.y)
				{
					g_player.position.y += overlapY;
				}
				else
				{
					g_player.position.y -= overlapY;
				}
			}

			g_player.velocity = { 0.0f,0.0f,0.0f };
		}
	}
}

float NoMinus(float value)
{
	if (value < 0.0f)
	{
		return value * -1.0f;
	}

	return value;
}

float ToRadian(float angle)
{
	return angle * (3.14f / 180.0f);
}
