/*
* +-------------------------------------+
* File   : [Camera.h]
* Author : Shim KyuHyun
* Date   : 2026/12/18
*
*
* ÉJÉÅÉâêßå‰
*
* +-------------------------------------+
*/
#pragma once
#include <DirectXMath.h>
enum class SCENE;

class Camera
{
public:
	Camera() = default;
	virtual ~Camera() = default;

	virtual void Initialize(void) {};
	virtual void Update(void) {};

	DirectX::XMFLOAT3 GetPosition(void) const
	{
		return m_position;
	}
	DirectX::XMFLOAT3 GetTarget(void) const
	{
		return m_target;
	}
	DirectX::XMFLOAT3 GetRotation(void) const
	{
		return m_rotation;
	}
	const DirectX::XMMATRIX& GetView(void) const;
	const DirectX::XMMATRIX& GetProjection(void) const;
	DirectX::XMFLOAT3 GetForwardNormalized(void) const;
	DirectX::XMFLOAT3 GetRightNormalized(void) const;

protected:
	DirectX::XMFLOAT3 m_position{ 0.0f,0.0f,0.0f };
	DirectX::XMFLOAT3 m_rotation{ 0.0f, 0.0f, 0.0f };
	DirectX::XMFLOAT3 m_target{ 0.0f, 0.0f, 0.0f };
	DirectX::XMMATRIX m_view;
	DirectX::XMMATRIX m_projection;
	float m_distance{ 1.0f };

};

constexpr DirectX::XMFLOAT3 VECTOR_UP = { 0.0f,1.0f,0.0f };

void CameraInitialize(SCENE scene);
void CameraFinalize(void);
void CameraUpdate(void);
const Camera* GetCamera(void);





/*




const DirectX::XMMATRIX& GetViewMatrix(void);
const DirectX::XMMATRIX& GetProjectionMatrix(void);
DirectX::XMFLOAT3 GetCameraForwardNormalized(void);
DirectX::XMFLOAT3 GetCameraRightNormalized(void);
DirectX::XMFLOAT3 GetCameraPosition(void);
DirectX::XMFLOAT3 GetCameraTarget(void);
*/