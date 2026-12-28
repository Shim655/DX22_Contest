/*
* +-------------------------------------+
* File   : [debugScene.h]
* Author : 沈揆賢
* Date   : 2026/12/14
*
*
* デバッグ用のシーン
* +-------------------------------------+
*/
#pragma once
#include <string>

struct MapData
{
	std::wstring fileName{};
	std::wstring path{};
};

void DebugSceneInitialize(void);
void DebugSceneFinalize(void);
void DebugSceneUpdate(void);
void DebugSceneDraw(void);

const MapData& GetMapData(void);
void GoToGameScene(void);
void GoToEditScene(void);
