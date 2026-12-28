/*
* +-------------------------------------+
* File   : [debugScene.cpp]
* Author : 沈揆賢
* Date   : 2026/12/14
*
*
* デバッグ用のシーン
* +-------------------------------------+
*/
#include <Windows.h>
#include <DirectXMath.h>
#include "debugScene.h"
#include "main.h"
#include "shader.h"
#include "keyboard.h"
#include "mouse.h"
#include "uiManager.h"
#include "text.h"
#include "color.h"
using namespace DirectX;

static constexpr int MAX_SAVE_DATA = 100;
static constexpr float TEXT_SPACE = 50.0f;


static MapData* g_saveData[MAX_SAVE_DATA]{ nullptr };
static MapData g_dataSelected{};
static int g_index{ 0 };
static XMFLOAT2 g_textPosition{ 0.0f,0.0f };
static bool g_goToGameScene{ false };
static bool g_goToEditScene{ false };

void DebugSceneInitialize(void)
{
	UIManagerInitialize(SCENE::DEBUG);

	//---------------------------------
	//ここからマップデータを読み込む
	WIN32_FIND_DATAW dataFound;

	HANDLE hFind = FindFirstFileW(L"MapData\\*.txt", &dataFound);

	for (int i = 0;i < MAX_SAVE_DATA;++i)
	{
		//.txtファイルのみ処理する
		if ((dataFound.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == false)
		{
			g_saveData[i] = new MapData;
			g_saveData[i]->fileName = dataFound.cFileName;
			g_saveData[i]->path = std::wstring{ L"MapData\\" } + dataFound.cFileName;
		}

		//次のファイルが見つからないと終了
		if (FindNextFileW(hFind, &dataFound) == false)
		{
			break;
		}
	}

	FindClose(hFind);
	//ここまで
	//---------------------------------


	g_index = 0;
	g_textPosition = { 50.0f,300.0f };
	g_goToGameScene = false;
	g_goToEditScene = false;
}

void DebugSceneFinalize(void)
{
	UIManagerFinalize();

	for (int i = 0;i < MAX_SAVE_DATA;++i)
	{
		if (g_saveData[i])
		{
			delete g_saveData[i];
			g_saveData[i] = nullptr;
		}
	}
}

void DebugSceneUpdate(void)
{
	UIManagerUpdate();

	if (Keyboard_IsKeyTrigger(KK_UP) || GetMouseState(MOUSE::WHEEL_UP))
	{
		g_index--;
		if (g_index < 0)
		{
			g_index = 0;
		}
		else
		{
			g_textPosition.y += TEXT_SPACE;
		}
	}
	if (Keyboard_IsKeyTrigger(KK_DOWN) || GetMouseState(MOUSE::WHEEL_DOWN))
	{
		g_index++;
		if (g_index >= MAX_SAVE_DATA)
		{
			g_index = MAX_SAVE_DATA - 1;
		}
		else
		{
			g_textPosition.y -= TEXT_SPACE;
		}
	}
	if (Keyboard_IsKeyTrigger(KK_ENTER))
	{
		if (g_saveData[g_index])
		{
			g_dataSelected.fileName = g_saveData[g_index]->fileName;
			g_dataSelected.path = g_saveData[g_index]->path;

			SetScene(SCENE::EDIT);
		}
	}
	if (g_goToGameScene)
	{
		if (g_saveData[g_index])
		{
			g_dataSelected.fileName = g_saveData[g_index]->fileName;
			g_dataSelected.path = g_saveData[g_index]->path;

			SetScene(SCENE::GAME);
		}
		else
		{
			g_goToGameScene = false;
		}
	}
	if (g_goToEditScene)
	{
		if (g_saveData[g_index])
		{
			g_dataSelected.fileName = g_saveData[g_index]->fileName;
			g_dataSelected.path = g_saveData[g_index]->path;

			SetScene(SCENE::EDIT);
		}
		else
		{
			g_goToEditScene = false;
		}
	}
}

void DebugSceneDraw(void)
{
	Shader_SetLight(false);

	UIManagerDraw();

	std::wstring text;
	XMFLOAT2 textPosition;
	XMFLOAT4 textColor;
	float scale;

	for (int i = 0;i < MAX_SAVE_DATA;i++)
	{
		textPosition = { g_textPosition.x,g_textPosition.y + (TEXT_SPACE * i) };


		if (i == g_index)
		{
			textColor = GetColorCode(COLOR::WHITE);
			scale = 1.0f;
		}
		else
		{
			textColor = GetColorCode(COLOR::BLACK, 0.3f);
			scale = 0.8f;
		}

		if (g_saveData[i] == nullptr)
		{
			text = std::to_wstring(i) + std::wstring{ L" : NO DATA" };
		}
		else
		{
			text = std::to_wstring(i) + std::wstring{ L" : " } + g_saveData[i]->fileName;
		}
		DrawSpriteText(text, textPosition, scale, textColor);
	}
}

const MapData& GetMapData(void)
{
	return g_dataSelected;
}

void GoToGameScene(void)
{
	g_goToGameScene = true;
}

void GoToEditScene(void)
{
	g_goToEditScene = true;
}