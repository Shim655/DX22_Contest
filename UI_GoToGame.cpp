/*
* +-------------------------------------+
* File   : [UI_GoToGame.cpp]
* Author : 沈揆賢
* Date   : 2026/12/15
*
*
* ゲームシーンに移動するボタン
*
* +-------------------------------------+
*/
#include "UI_GoToGame.h"
#include "main.h"
#include "mouse.h"
#include "debugScene.h"

void UI_GoToGame::Initialize(void)
{
	GameObject::SetTexture(L"Asset\\Fade.png");
	SetMessage(L"Play");
}

void UI_GoToGame::Update(void)
{
	if (IsOnMouse())
	{
		if(GetMouseState(MOUSE::BUTTON_LEFT_UP))
		{
			GoToGameScene();
		}
	}
}
