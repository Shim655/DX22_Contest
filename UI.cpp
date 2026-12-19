/*
* +-------------------------------------+
* File   : [UI.h]
* Author : íæùÑå´
* Date   : 2026/11/24
*
*
* ëSUIÇÃäÓíÍÉNÉâÉX
* +-------------------------------------+
*/
#include "UI.h"
#include "mouse.h"
#include "sprite.h"
#include "text.h"
#include "color.h"
using namespace DirectX;

UI::UI(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size)
{
	GameObject::SetPosition({ position.x,position.y,0.0f });
	GameObject::SetSize({ size.x,size.y,0.0f });
}

bool UI::IsOnMouse(void)
{
	const XMFLOAT3 position = GameObject::GetPosition();
	const XMFLOAT3 size = GameObject::GetSize();

	const float top = position.y - size.y * 0.5f;
	const float bottom = position.y + size.y * 0.5f;
	const float left = position.x - size.x * 0.5f;
	const float right = position.x + size.x * 0.5f;

	const XMINT2 mousePosition = GetMousePosition();
	const float x = (float)mousePosition.x;
	const float y = (float)mousePosition.y;

	if (y<top || y>bottom)
	{
		return false;
	}
	if (x<left || x>right)
	{
		return false;
	}
	return true;
}

void UI::Initialize(void)
{
	GameObject::SetTexture(L"Asset\\Fade.png");
	SetMessage(L"NO MESSAGE");
}

void UI::Draw(void) const
{
	const XMFLOAT3 position = GameObject::GetPosition();
	const XMFLOAT3 rotation = GameObject::GetRotation();
	const XMFLOAT3 size = GameObject::GetSize();

	DrawSprite({ position.x,position.y }, { size.x,size.y }, rotation.z, GameObject::GetTextureId(), GameObject::GetColor());

	DrawSpriteText(m_message, { position.x - 50.0f,position.y }, 0.5f, GetColorCode(COLOR::BLACK));
}
