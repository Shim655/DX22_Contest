/*
* +-------------------------------------+
* File   : [gameScene.h]
* Author : 沈揆賢
* Date   : 2026/12/04
*
*
* ゲームシーン
* +-------------------------------------+
*/
#include "main.h"
#include "shader.h"
#include "camera.h"
#include "field.h"
#include "player.h"
#include "pointLight.h"

void GameSceneInitialize(void)
{
	PointLightInitialize();
	FieldInitialize();
	PlayerInitialize();
	CameraInitialize(SCENE::GAME);
}

void GameSceneFinalize(void)
{
	CameraFinalize();//要らないから消してもいい
	FieldFinalize();
	PlayerFinalize();
}

void GameSceneUpdate(void)
{
	CameraUpdate();
	FieldUpdate();
	PlayerUpdate();
}

void GameSceneDraw(void)
{
	Shader_SetLight(true);
	Shader_SetPointLights(GetPointLightConstantBuffer());

	FieldDraw();
	PlayerDraw();
}
