/*
* +-------------------------------------+
* File   : [uiManager.h]
* Author : ’¾„Œ«
* Date   : 2026/12/17
*
*
* UI‚ğŠÇ—‚·‚é
*
* +-------------------------------------+
*/
#pragma once
enum class SCENE;

void UIManagerInitialize(SCENE scene);
void UIManagerFinalize(void);
void UIManagerUpdate(void);
void UIManagerDraw(void);
