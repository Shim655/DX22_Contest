/*
* +-------------------------------------+
* File   : [GameWorld.h]
* Author : Shim KyuHyun
* Date   : 2026/12/19
*
*
* ゲームワールド内のオブジェクトを管理する
*
* +-------------------------------------+
*/
#pragma once
#include <memory>
#include <DirectXMath.h>
//#include "GameObject.h"
class GameObject;
enum class TAG;

class GameWorld
{
public:
	GameWorld() = default;

	void Update(void);
	void Draw(void) const;
	void CreateObject(TAG tag, DirectX::XMFLOAT3 position, DirectX::XMFLOAT3 rotation, DirectX::XMFLOAT3 size);
	GameObject* RayCasting(DirectX::XMFLOAT3 startPosition, DirectX::XMFLOAT3 direction, DirectX::XMFLOAT3& hitNormal);

private:
	static constexpr int MAX_OBJECTS = 1024;

	std::unique_ptr<GameObject> m_objects[MAX_OBJECTS]{ nullptr };
};