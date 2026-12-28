/*
* +-------------------------------------+
* File   : [gameScene.h]
* Author : íæùÑå´
* Date   : 2026/12/04
*
*
* ÉQÅ[ÉÄÉVÅ[Éì
* +-------------------------------------+
*/
#include <memory>
#include "main.h"
#include "shader.h"
#include "camera.h"
#include "GameWorld.h"
#include "player.h"
#include "pointLight.h"
#include "debugScene.h"

std::unique_ptr<GameWorld> g_gameWorld{ nullptr };

void GameSceneInitialize(void)
{
	PointLightInitialize();

	g_gameWorld = std::make_unique<GameWorld>();
	g_gameWorld->LoadMapDate(GetMapData().path);

	PlayerInitialize();
	CameraInitialize(SCENE::GAME);
}

void GameSceneFinalize(void)
{
	CameraFinalize();
	PlayerFinalize();
}

void GameSceneUpdate(void)
{
	CameraUpdate();
	PlayerUpdate();
	g_gameWorld->Update();
}

void GameSceneDraw(void)
{
	Shader_SetLight(true);
	Shader_SetPointLights(GetPointLightConstantBuffer());

	g_gameWorld->Draw();
	PlayerDraw();
}

GameWorld* GetGameWorld(void)
{
	return g_gameWorld.get();
}
