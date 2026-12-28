/*
* +-------------------------------------+
* File   : [UI_GoToEdit.cpp]
* Author : 沈揆賢
* Date   : 2026/12/18
*
*
* エディターシーンに移動するボタン
*
* +-------------------------------------+
*/
#include "UI_GoToEdit.h"
#include "main.h"
#include "mouse.h"
#include "debugScene.h"

void UI_GoToEdit::Initialize(void)
{
	GameObject::SetTexture(L"Asset\\Fade.png");
	SetMessage(L"Edit");
}

void UI_GoToEdit::Update(void)
{
	if (IsOnMouse())
	{
		if (GetMouseState(MOUSE::BUTTON_LEFT_UP))
		{
			GoToEditScene();
		}
	}
}
