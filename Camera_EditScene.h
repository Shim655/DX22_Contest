/*
* +-------------------------------------+
* File   : [Camera_EditScene.h]
* Author : Shim KyuHyun
* Date   : 2026/12/18
*
*
* エディターシーンのカメラ制御
*
* +-------------------------------------+
*/
#pragma once
#include "Camera.h"

class Camera_EditScene : public Camera
{
public:
	void Initialize(void) override;
	void Update(void) override;
};
