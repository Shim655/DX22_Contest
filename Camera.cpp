/*
* +-------------------------------------+
* File   : [camera.cpp]
* Author : Shim KyuHyun
* Date   : 2026/12/18
*
*
* ƒJƒƒ‰§Œä
*
* +-------------------------------------+
*/
#include "main.h"
#include "directX11.h"
#include "Camera.h"
#include "Camera_EditScene.h"
#include "Camera_GameScene.h"
using namespace DirectX;

static Camera* g_camera{ nullptr };

const Camera* GetCamera(void)
{
	return g_camera;
}

void CameraInitialize(SCENE scene)
{
	switch (scene)
	{
	case SCENE::NONE:
		break;
	case SCENE::TITLE:
		break;
	case SCENE::GAME:
		g_camera = new Camera_GameScene;
		break;
	case SCENE::RESULT:
		break;
	case SCENE::DEBUG:
		break;
	case SCENE::EDIT:
		g_camera = new Camera_EditScene;
		break;
	default:
		break;
	}

	g_camera->Initialize();
}

void CameraFinalize(void)
{
	if (g_camera)
	{
		delete g_camera;
		g_camera = nullptr;
	}
}

void CameraUpdate(void)
{
	g_camera->Update();
}

const DirectX::XMMATRIX& Camera::GetView(void) const
{
	return XMMatrixLookAtLH(XMLoadFloat3(&m_position), XMLoadFloat3(&m_target), XMLoadFloat3(&VECTOR_UP));
}

const DirectX::XMMATRIX& Camera::GetProjection(void) const
{
	return XMMatrixPerspectiveFovLH(1.0f, (float)SCREEN_WIDTH / SCREEN_HEIGHT, 0.1f, 1000.0f);
}

DirectX::XMFLOAT3 Camera::GetForwardNormalized(void) const
{
	XMFLOAT3 forward;
	forward.x = m_target.x - m_position.x;
	forward.y = m_target.y - m_position.y;
	forward.z = m_target.z - m_position.z;

	const float length = sqrtf(
		forward.x * forward.x +
		forward.y * forward.y +
		forward.z * forward.z);
	if (length != 0.0f)
	{
		forward.x /= length;
		forward.y /= length;
		forward.z /= length;
	}

	return forward;
}

DirectX::XMFLOAT3 Camera::GetRightNormalized(void) const
{
	XMFLOAT3 forward;
	forward.x = m_target.x - m_position.x;
	forward.y = m_target.y - m_position.y;
	forward.z = m_target.z - m_position.z;

	XMFLOAT3 right;
	right.x = VECTOR_UP.y * forward.z - VECTOR_UP.z * forward.y;
	right.y = VECTOR_UP.z * forward.x - VECTOR_UP.x * forward.z;
	right.z = VECTOR_UP.x * forward.y - VECTOR_UP.y * forward.x;

	const float length = sqrtf(
		right.x * right.x +
		right.y * right.y +
		right.z * right.z);
	if (length != 0.0f)
	{
		right.x /= length;
		right.y /= length;
		right.z /= length;
	}

	return right;
}



