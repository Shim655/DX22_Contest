/*
* +-------------------------------------+
* File   : [Camera_GameScene.cpp]
* Author : Shim KyuHyun
* Date   : 2026/12/18
*
*
* ゲームシーンのカメラ制御
*
* +-------------------------------------+
*/
#include "Camera_GameScene.h"
#include "keyboard.h"
#include "mouse.h"
#include "player.h"
using namespace DirectX;


void Camera_GameScene::Initialize(void)
{
	const Player player = GetPlayer();

	m_position = player.position;
	m_rotation = { 0.0f,0.0f,0.0f };
	m_target = { player.position.x,player.position.y,player.position.z + 1.0f };
	m_distance = 1.0f;
	m_view = XMMatrixIdentity();
	m_projection = XMMatrixIdentity();

	SetCursorPos(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);
}

void Camera_GameScene::Update(void)
{
	const Player player = GetPlayer();
	const XMINT2 mousePosition0 = GetMousePosition();
	POINT mousePosition;
	GetCursorPos(&mousePosition);

	//位置
	m_position = { player.position.x,player.position.y + 0.5f ,player.position.z };

	//カメラ回転
	constexpr float SENSITIVE = 0.005f;
	constexpr float MAX_ANGLE_X = 90.0f * (3.14f / 180.0f);

	const int horizontal = (SCREEN_WIDTH / 2) - mousePosition.x;
	const int vertical = (SCREEN_HEIGHT / 2) - mousePosition.y;
	SetCursorPos(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);

	m_rotation.y -= horizontal * SENSITIVE;
	m_rotation.x += vertical * SENSITIVE;
	if (m_rotation.x > MAX_ANGLE_X)
	{
		m_rotation.x = MAX_ANGLE_X;
	}
	if (m_rotation.x < -MAX_ANGLE_X)
	{
		m_rotation.x = -MAX_ANGLE_X;
	}


	m_target.x = m_position.x + sinf(m_rotation.y);
	m_target.y = m_position.y + sinf(m_rotation.x);
	m_target.z = m_position.z + cosf(m_rotation.y);
}
