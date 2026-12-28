/*
* +-------------------------------------+
* File   : [editScene.cpp]
* Author : 沈揆賢
* Date   : 2026/12/17
*
*
* エディターシーン
* +-------------------------------------+
*/
#include <Windows.h>
#include "editScene.h"
#include "main.h"
#include "debugScene.h"
#include "shader.h"
#include "keyboard.h"
#include "editPlayer.h"
#include "Camera.h"
#include "GameObject.h"
#include "GameWorld.h"
using namespace DirectX;

static std::unique_ptr<GameWorld> g_editWorld{ nullptr };

void EditSceneInitialize(void)
{
	Edit_PlayerInitialize();
	CameraInitialize(SCENE::EDIT);
	Shader_SetLight(false);

	g_editWorld = std::make_unique<GameWorld>();
	//g_editWorld->CreateObject(TAG::WALL, { 0.0f,0.0f,0.0f }, { 0.0f,0.0f,0.0f }, { 1.0f,1.0f,1.0f });
	g_editWorld->LoadMapDate(GetMapData().path);
}

void EditSceneFinalize(void)
{
	CameraFinalize();
	Edit_PlayerFinalize();
}

void EditSceneUpdate(void)
{
	Edit_PlayerUpdate();
	CameraUpdate();
	g_editWorld->Update();


	if (Keyboard_IsKeyDown(KK_LEFTCONTROL) && Keyboard_IsKeyTrigger(KK_S))
	{
		if (MessageBox(nullptr, "保存しますか？", "確認", MB_OKCANCEL) == IDOK)
		{
			g_editWorld->SaveMapDate(GetMapData().path);
			MessageBox(nullptr, "保存しました！", "確認", MB_OK);
		}
	}
	if (Keyboard_IsKeyTrigger(KK_ESCAPE))
	{
		if (MessageBox(nullptr, "戻りますか？", "確認", MB_OKCANCEL) == IDOK)
		{
			SetScene(SCENE::DEBUG);
		}
	}
}

void EditSceneDraw(void)
{
	g_editWorld->Draw();

	Edit_PlayerDraw();
}

GameWorld* GetEditWorld(void)
{
	return g_editWorld.get();
}