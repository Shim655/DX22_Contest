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
#include <cassert>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "shader.h"
#include "model.h"
#include "GameWorld.h"
#include "GameObject.h"
#include "Block.h"
#include "Torch.h"
using namespace DirectX;

GameWorld::GameWorld() = default;
GameWorld::~GameWorld() = default;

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

		if (object->GetTag() == TAG::TORCH)
		{
			object->Draw();
		}
		else
		{
			Shader_SetMatrix3D(object->GetPosition(), object->GetRotation(), object->GetSize());
			DrawModel3D(object->GetModelId(), object->GetColor());
		}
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
			object->SetModel3D("Asset\\Stone_001.fbx");
			break;
		case TAG::LIGHT:
			break;
		case TAG::TORCH:
			object = std::make_unique<Torch>(tag, position, rotation, size);
			object->SetModel3D("Asset\\Torch_002.fbx");
			break;
		default:
			break;
		}

		object->Initialize();
		return;
	}

	return;
}

GameObject* GameWorld::RayCasting(DirectX::XMFLOAT3 startPosition, DirectX::XMFLOAT3 direction, DirectX::XMFLOAT3& hitNormal) const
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

void GameWorld::PlayerHitCheck(DirectX::XMFLOAT3& position, DirectX::XMFLOAT3 size) const
{
	constexpr float HALF_BLOCK_SIZE = 0.5f;
	const XMFLOAT3 HALF_PLAYER_SIZE = { size.x * 0.5f,size.y * 0.5f,size.z * 0.5f };

	for (const auto& block : m_objects)
	{
		if (!block)
		{
			continue;
		}

		const XMFLOAT3 blockPosition = block->GetPosition();

		const float PLAYER_RIGHT = position.x + HALF_PLAYER_SIZE.x;
		const float PLAYER_LEFT = position.x - HALF_PLAYER_SIZE.x;
		const float PLAYER_TOP = position.y + HALF_PLAYER_SIZE.y;
		const float PLAYER_BOTTOM = position.y - HALF_PLAYER_SIZE.y;
		const float PLAYER_FRONT = position.z + HALF_PLAYER_SIZE.z;
		const float PLAYER_BACK = position.z - HALF_PLAYER_SIZE.z;

		const float BLOCK_RIGHT = blockPosition.x + HALF_BLOCK_SIZE;
		const float BLOCK_LEFT = blockPosition.x - HALF_BLOCK_SIZE;
		const float BLOCK_TOP = blockPosition.y + HALF_BLOCK_SIZE;
		const float BLOCK_BOTTOM = blockPosition.y - HALF_BLOCK_SIZE;
		const float BLOCK_FRONT = blockPosition.z + HALF_BLOCK_SIZE;
		const float BLOCK_BACK = blockPosition.z - HALF_BLOCK_SIZE;

		if (PLAYER_TOP > BLOCK_BOTTOM && PLAYER_BOTTOM < BLOCK_TOP &&
			PLAYER_FRONT > BLOCK_BACK && PLAYER_BACK < BLOCK_FRONT &&
			PLAYER_RIGHT > BLOCK_LEFT && PLAYER_LEFT < BLOCK_RIGHT)
		{
			const float overlapX = HALF_BLOCK_SIZE + HALF_PLAYER_SIZE.x - NoMinus(position.x - blockPosition.x);
			const float overlapY = HALF_BLOCK_SIZE + HALF_PLAYER_SIZE.y - NoMinus(position.y - blockPosition.y);
			const float overlapZ = HALF_BLOCK_SIZE + HALF_PLAYER_SIZE.z - NoMinus(position.z - blockPosition.z);

			if (overlapX < overlapY && overlapX < overlapZ)
			{
				//左右
				if (position.x > blockPosition.x)
				{
					position.x += overlapX;
				}
				else
				{
					position.x -= overlapX;
				}
			}
			else if (overlapZ < overlapX && overlapZ < overlapY)
			{
				//前後
				if (position.z > blockPosition.z)
				{
					position.z += overlapZ;
				}
				else
				{
					position.z -= overlapZ;
				}
			}
			else
			{
				//地面
				if (position.y > blockPosition.y)
				{
					position.y += overlapY;
				}
				else
				{
					position.y -= overlapY;
				}
			}

		}

	}
}

void GameWorld::LoadMapDate(const std::wstring& fileName)
{
	std::ifstream mapData;
	mapData.open(fileName);
	assert(mapData.is_open());

	std::string line;
	char comma;
	char enter;

	int tag;
	XMFLOAT3 position;
	XMFLOAT3 rotation;
	XMFLOAT3 size;

	while (std::getline(mapData, line))
	{
		std::stringstream ss(line);

		ss >> tag;ss >> comma;
		ss >> position.x;ss >> comma;
		ss >> position.y;ss >> comma;
		ss >> position.z;ss >> comma;
		ss >> rotation.x;ss >> comma;
		ss >> rotation.y;ss >> comma;
		ss >> rotation.z;ss >> comma;
		ss >> size.x;ss >> comma;
		ss >> size.y;ss >> comma;
		ss >> size.z;

		CreateObject(static_cast<TAG>(tag), position, rotation, size);
	};

	mapData.close();
}

void GameWorld::SaveMapDate(const std::wstring& fileName) const
{
	std::ofstream mapData;
	mapData.open(fileName);
	assert(mapData.is_open());

	for (const auto& object : m_objects)
	{
		if (!object)
		{
			continue;
		}

		const int tag = static_cast<int>(object->GetTag());
		const XMFLOAT3 position = object->GetPosition();
		const XMFLOAT3 rotation = object->GetRotation();
		const XMFLOAT3 size = object->GetSize();

		mapData << tag;mapData << ',';
		mapData << position.x;mapData << ',';
		mapData << position.y;mapData << ',';
		mapData << position.z;mapData << ',';
		mapData << rotation.x;mapData << ',';
		mapData << rotation.y;mapData << ',';
		mapData << rotation.z;mapData << ',';
		mapData << size.x;mapData << ',';
		mapData << size.y;mapData << ',';
		mapData << size.z;
		mapData << '\n';
	}

	mapData.close();
}

float GameWorld::NoMinus(float value) const
{
	if (value < 0.0f)
	{
		return value * -1.0f;
	}

	return value;
}
