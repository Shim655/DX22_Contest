/*
* +-------------------------------------+
* File   : [uiManager.cpp]
* Author : ’¾„Œ«
* Date   : 2026/12/17
*
*
* UI‚ðŠÇ—‚·‚é
*
* +-------------------------------------+
*/
#include "uiManager.h"
#include "main.h"
#include "UI_GoToGame.h"
#include "UI_GoToEdit.h"

static constexpr int MAX_UI = 100;

static UI* g_UIs[MAX_UI]{ nullptr };

void UIManagerInitialize(SCENE scene)
{
	switch (scene)
	{
	case SCENE::NONE:
		break;
	case SCENE::TITLE:
		break;
	case SCENE::GAME:
		break;
	case SCENE::RESULT:
		break;
	case SCENE::DEBUG:
		g_UIs[0] = new UI_GoToGame({ 800.0f,300.0f }, { 200.0f,100.0f });
		g_UIs[1] = new UI_GoToEdit({ 800.0f,500.0f }, { 200.0f,100.0f });
		break;
	case SCENE::EDIT:
		break;
	default:
		break;
	}

	for (UI*& ui : g_UIs)
	{
		if (ui == nullptr)
		{
			continue;
		}

		ui->Initialize();
	}
}

void UIManagerFinalize(void)
{
	for (UI*& ui : g_UIs)
	{
		if (ui)
		{
			delete ui;
			ui = nullptr;
		}
	}
}

void UIManagerUpdate(void)
{
	for (UI* ui : g_UIs)
	{
		if (ui == nullptr)
		{
			continue;
		}

		ui->Update();
	}
}

void UIManagerDraw(void)
{
	for (const UI* ui : g_UIs)
	{
		if (ui == nullptr)
		{
			continue;
		}

		ui->Draw();
	}
}
