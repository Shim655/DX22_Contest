/*
* +-------------------------------------+
* File   : [UI.h]
* Author : ’¾„Œ«
* Date   : 2026/11/24
*
*
* ‘SUI‚ÌŠî’êƒNƒ‰ƒX
* +-------------------------------------+
*/
#pragma once

#include <string>
#include "GameObject.h"

class UI : public GameObject
{
public:
	UI() = default;
	UI(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size);

	bool IsOnMouse(void);

	void Initialize(void) override;
	void Draw(void) const override;

	void SetMessage(const std::wstring& message)
	{
		m_message = message;
	}

	const std::wstring& GetUIMessage(void) const
	{
		return m_message;
	}

private:
	std::wstring m_message{};
};
