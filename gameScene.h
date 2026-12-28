/*
* +-------------------------------------+
* File   : [gameScene.h]
* Author : ’¾„Œ«
* Date   : 2026/12/04
*
*
* ƒQ[ƒ€ƒV[ƒ“
* +-------------------------------------+
*/
#pragma once
class GameWorld;

void GameSceneInitialize(void);
void GameSceneFinalize(void);
void GameSceneUpdate(void);
void GameSceneDraw(void);

GameWorld* GetGameWorld(void);