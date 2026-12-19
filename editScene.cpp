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
#include "editScene.h"
#include "main.h"
#include "shader.h"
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
	g_editWorld->CreateObject(TAG::WALL, { 0.0f,0.0f,0.0f }, { 0.0f,0.0f,0.0f }, { 1.0f,1.0f,1.0f });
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