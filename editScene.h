/*
* +-------------------------------------+
* File   : [editScene.h]
* Author : 沈揆賢
* Date   : 2026/12/17
*
*
* エディターシーン
* +-------------------------------------+
*/
#pragma once
class GameWorld;

void EditSceneInitialize(void);
void EditSceneFinalize(void);
void EditSceneUpdate(void);
void EditSceneDraw(void);

GameWorld* GetEditWorld(void);
