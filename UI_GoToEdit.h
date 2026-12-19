/*
* +-------------------------------------+
* File   : [UI_GoToEdit.h]
* Author : 沈揆賢
* Date   : 2026/12/18
*
*
* エディターシーンに移動するボタン
*
* +-------------------------------------+
*/
#pragma once
#include "UI.h"

class UI_GoToEdit : public UI
{
public:
	UI_GoToEdit(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size)
		:UI(position, size) {
	}

	void Initialize(void) override;
	void Update(void) override;
};