/*
* +-------------------------------------+
* File   : [GameWorld.cpp]
* Author : Shim KyuHyun
* Date   : 2026/12/19
*
*
* ゲームワールド内のオブジェクトを管理する
*
* +-------------------------------------+
*/
#include <algorithm>
#include "GameWorld.h"
#include "GameObject.h"
#include "Block.h"
using namespace DirectX;

void GameWorld::Update(void)
{
	for (auto& object : m_objects)
	{
		if (object == nullptr)
		{
			continue;
		}

		object->Update();
	}

	for (auto& object : m_objects)
	{
		if (object == nullptr)
		{
			continue;
		}

		if (object->IsDestroy())
		{
			object.reset(nullptr);
		}
	}
}

void GameWorld::Draw(void) const
{
	for (const auto& object : m_objects)
	{
		if (!object)
		{
			continue;
		}

		object->Draw();
	}
}

void GameWorld::CreateObject(TAG tag, DirectX::XMFLOAT3 position, DirectX::XMFLOAT3 rotation, DirectX::XMFLOAT3 size)
{
	for (auto& object : m_objects)
	{
		if (object)
		{
			continue;
		}

		switch (tag)
		{
		case TAG::NONE:
			break;
		case TAG::WALL:
		case TAG::GROUND:
			object = std::make_unique<Block>(tag, position, rotation, size);
			break;
		case TAG::LIGHT:
			break;
		default:
			break;
		}

		object->Initialize();
		return;
	}

	return;
}

GameObject* GameWorld::RayCasting(DirectX::XMFLOAT3 startPosition, DirectX::XMFLOAT3 direction, DirectX::XMFLOAT3& hitNormal)
{
	constexpr float MAX = 10000.0f;
	GameObject* objectFound = nullptr;
	float distance = 10.0f;

	for (const auto& object : m_objects)
	{
		if (!object)
		{
			continue;
		}

		const XMFLOAT3 position = object->GetPosition();
		const XMFLOAT3 size = object->GetSize();

		float x1, x2, y1, y2, z1, z2;
		if (direction.x == 0.0f)
		{
			if (startPosition.x > position.x + size.x * 0.5f || startPosition.x < position.x - size.x * 0.5f)
			{
				continue;
			}
			x1 = MAX;
			x2 = -MAX;
		}
		else
		{
			x1 = ((position.x - size.x * 0.5f) - startPosition.x) / direction.x;
			x2 = ((position.x + size.x * 0.5f) - startPosition.x) / direction.x;
		}
		if (direction.y == 0.0f)
		{
			if (startPosition.y > position.y + size.y * 0.5f || startPosition.y < position.y - size.y * 0.5f)
			{
				continue;
			}
			y1 = MAX;
			y2 = -MAX;
		}
		else
		{
			y1 = ((position.y - size.y * 0.5f) - startPosition.y) / direction.y;
			y2 = ((position.y + size.y * 0.5f) - startPosition.y) / direction.y;
		}
		if (direction.z == 0.0f)
		{
			if (startPosition.z > position.z + size.z * 0.5f || startPosition.z < position.z - size.z * 0.5f)
			{
				continue;
			}
			z1 = MAX;
			z2 = -MAX;
		}
		else
		{
			z1 = ((position.z - size.z * 0.5f) - startPosition.z) / direction.z;
			z2 = ((position.z + size.z * 0.5f) - startPosition.z) / direction.z;
		}
		//const float x1 = ((position.x - size.x * 0.5f) - startPosition.x) / direction.x;
		//const float x2 = ((position.x + size.x * 0.5f) - startPosition.x) / direction.x;
		//const float y1 = ((position.y - size.y * 0.5f) - startPosition.y) / direction.y;
		//const float y2 = ((position.y + size.y * 0.5f) - startPosition.y) / direction.y;
		//const float z1 = ((position.z - size.z * 0.5f) - startPosition.z) / direction.z;
		//const float z2 = ((position.z + size.z * 0.5f) - startPosition.z) / direction.z;

		const float minX = std::min(x1, x2);
		const float maxX = std::max(x1, x2);
		const float minY = std::min(y1, y2);
		const float maxY = std::max(y1, y2);
		const float minZ = std::min(z1, z2);
		const float maxZ = std::max(z1, z2);

		float enterTime = std::max(minX, minY);
		enterTime = std::max(enterTime, minZ);

		float exitTime = std::min(maxX, maxY);
		exitTime = std::min(exitTime, maxZ);


		if (enterTime <= exitTime && enterTime >= 0.0f)
		{
			if (enterTime <= distance)
			{
				distance = enterTime;
				objectFound = object.get();

				if (enterTime == minX)
				{
					if (direction.x > 0)
					{
						hitNormal = { -1.0f,0.0f,0.0f };
					}
					else
					{
						hitNormal = { 1.0f,0.0f,0.0f };
					}
				}
				else if (enterTime == minY)
				{
					if (direction.y > 0)
					{
						hitNormal = { 0.0f,-1.0f,0.0f };
					}
					else
					{
						hitNormal = { 0.0f,1.0f,0.0f };
					}
				}
				else if (enterTime == minZ)
				{
					if (direction.z > 0)
					{
						hitNormal = { 0.0f,0.0f,-1.0f };
					}
					else
					{
						hitNormal = { 0.0f,0.0f,1.0f };
					}
				}
			}
		}

	}


	return objectFound;
}
