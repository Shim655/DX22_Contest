/*
* +-------------------------------------+
* File   : [GameObject.h]
* Author : 沈揆賢
* Date   : 2026/12/14
*
*
* ゲームに存在する全てのオブジェクトの基底クラス
* +-------------------------------------+
*/
#pragma once
#include <DirectXMath.h>

enum class TAG
{
	NONE,
	WALL,
	GROUND,
	LIGHT,
	TORCH,
	COUNT
};

class GameObject
{
public:
	GameObject() = default;
	GameObject(TAG tag)
		: m_tag{ tag } {
	}
	GameObject(TAG tag, DirectX::XMFLOAT3 position, DirectX::XMFLOAT3 rotation, DirectX::XMFLOAT3 size)
		: m_tag{ tag }
		, m_position{ position }
		, m_rotation{ rotation }
		, m_size{ size } {
	}
	virtual ~GameObject() = default;

	void SetPosition(DirectX::XMFLOAT3 position)
	{
		m_position = position;
	}
	void SetRotation(DirectX::XMFLOAT3 rotation)
	{
		m_rotation = rotation;
	}
	void SetSize(DirectX::XMFLOAT3 size)
	{
		m_size = size;
	}
	void SetColor(DirectX::XMFLOAT4 color)
	{
		m_color = color;
	}
	void SetModel3D(const char* fileName);
	void SetTexture(const wchar_t* fileName);

	DirectX::XMFLOAT3 GetPosition(void) const
	{
		return m_position;
	}
	DirectX::XMFLOAT3 GetRotation(void) const
	{
		return m_rotation;
	}
	DirectX::XMFLOAT3 GetSize(void) const
	{
		return m_size;
	}
	DirectX::XMFLOAT4 GetColor(void) const
	{
		return m_color;
	}
	TAG GetTag(void) const
	{
		return m_tag;
	}
	int GetModelId(void) const
	{
		return m_modelId;
	}
	int GetTextureId(void) const
	{
		return m_textureId;
	}
	bool IsDestroy(void) const
	{
		return m_isDestroy;
	}

	virtual void Initialize(void) {};
	virtual void Finalize(void) {};
	virtual void Update(void) {};
	virtual void Draw(void) const {};

	void Destroy(void)
	{
		m_isDestroy = true;
	}

private:
	DirectX::XMFLOAT3 m_position{ 0.0f,0.0f,0.0f };
	DirectX::XMFLOAT3 m_rotation{ 0.0f,0.0f,0.0f };
	DirectX::XMFLOAT3 m_size{ 1.0f,1.0f,1.0f };
	DirectX::XMFLOAT4 m_color{ 1.0f,1.0f,1.0f,1.0f };
	TAG m_tag{ TAG::NONE };
	int m_modelId{ -1 };
	int m_textureId{ -1 };
	bool m_isDestroy{ false };
};