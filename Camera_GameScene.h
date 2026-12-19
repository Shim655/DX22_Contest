/*
* +-------------------------------------+
* File   : [Camera_GameScene.h]
* Author : Shim KyuHyun
* Date   : 2026/12/18
*
*
* ゲームシーンのカメラ制御
*
* +-------------------------------------+
*/
#pragma once
#include "Camera.h"

class Camera_GameScene : public Camera
{
public:
	void Initialize(void) override;
	void Update(void) override;
};
