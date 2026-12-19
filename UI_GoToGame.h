/*
* +-------------------------------------+
* File   : [UI_GoToGame.h]
* Author : 沈揆賢
* Date   : 2026/12/15
*
*
* ゲームシーンに移動するボタン
*
* +-------------------------------------+
*/
#pragma once
#include "UI.h"

class UI_GoToGame : public UI
{
public:
	UI_GoToGame(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size)
		:UI(position, size) {
	}

	void Initialize(void) override;
	void Update(void) override;
};