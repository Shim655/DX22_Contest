/*
* +-------------------------------------+
* File   : [main.h]
* Author : Shim KyuHyun
* Date   : 2026/12/04
*
*
* GM22 OZ‡“¯ project
* AT12C241_19_’¾„Œ«
*
* +-------------------------------------+
*/
#pragma once

enum class SCENE
{
	NONE,
	TITLE,
	GAME,
	RESULT,
	DEBUG,
	EDIT,
};

void SetScene(SCENE nextScene);
SCENE GetScene(void);