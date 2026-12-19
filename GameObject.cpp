/*
* +-------------------------------------+
* File   : [GameObject.cpp]
* Author : 沈揆賢
* Date   : 2026/12/14
*
*
* ゲームに存在する全てのオブジェクトの基底クラス
* +-------------------------------------+
*/
#include "GameObject.h"
#include "model.h"
#include "texture.h"

void GameObject::SetModel3D(const char* fileName)
{
	m_modelId = LoadModel3D(fileName);
}

void GameObject::SetTexture(const wchar_t* fileName)
{
	m_textureId = LoadTexture(fileName);
}
