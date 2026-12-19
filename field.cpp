/*
* +-------------------------------------+
* File   : [field.cpp]
* Author : 沈揆賢
* Date   : 2026/12/05
*
*
* プレイヤーが存在するフィールド
* +-------------------------------------+
*/
#include <cassert>
#include <fstream>
#include <string>
#include <sstream>
#include "field.h"
#include "model.h"
#include "shader.h"
using namespace DirectX;


//---------------------------
//ここからプロトタイプ宣言
static constexpr int ToInt(FIELD_BLOCK_TYPE type)
{
	return static_cast<int>(type);
}
static void LoadFieldData(const char* fileName);
//ここまで
//---------------------------

static FieldBlock* g_pFieldBlocks[MAX_FIELD_BLOCK]{ nullptr };
static int g_blockModels[ToInt(FIELD_BLOCK_TYPE::COUNT)]{ -1 };


void FieldInitialize(void)
{
	LoadFieldData("Asset\\FieldData.txt");
	g_blockModels[ToInt(FIELD_BLOCK_TYPE::GROUND)] = LoadModel3D("Asset\\Ground_000.fbx");
	g_blockModels[ToInt(FIELD_BLOCK_TYPE::WALL)] = LoadModel3D("Asset\\Wall_000.fbx");
}

void FieldFinalize(void)
{
	for (int i = 0;i < MAX_FIELD_BLOCK;i++)
	{
		if (g_pFieldBlocks[i])
		{
			delete g_pFieldBlocks[i];
			g_pFieldBlocks[i] = nullptr;
		}
	}
}

void FieldUpdate(void)
{
}

void FieldDraw(void)
{
	for (const FieldBlock* block : g_pFieldBlocks)
	{
		if (block == nullptr)
		{
			continue;
		}

		Shader_SetMatrix3D(block->position, { 0.0f,0.0f,0.0f }, { 1.0f,1.0f,1.0f });
		//ModelDraw(g_pBlockModels[ToInt(block->type)]);
		DrawModel3D(g_blockModels[ToInt(block->type)]);
	}
}

void LoadFieldData(const char* fileName)
{
	std::ifstream fieldData;
	fieldData.open(fileName);
	assert(fieldData.is_open());

	std::string line;
	char comma;
	char enter;
	int type;


	while (std::getline(fieldData, line))
	{
		std::stringstream ss(line);

		FieldBlock block;
		ss >> block.position.x;
		ss >> comma;
		ss >> block.position.y;
		ss >> comma;
		ss >> block.position.z;
		ss >> comma;
		ss >> type;
		block.type = static_cast<FIELD_BLOCK_TYPE>(type);
		ss >> enter;

		for (int i = 0;i < MAX_FIELD_BLOCK;i++)
		{
			if (g_pFieldBlocks[i])
			{
				continue;
			}

			g_pFieldBlocks[i] = new FieldBlock{ block.position,block.type };
			break;
		}
	};


	fieldData.close();
}

void LoadFieldDataCSV(const char* fileName)
{

}

FieldBlock* GetFieldBlock(unsigned int index)
{
	if (index >= MAX_FIELD_BLOCK)
	{
		return nullptr;
	}

	return g_pFieldBlocks[index];
}
