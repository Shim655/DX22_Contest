/*
* +-------------------------------------+
* File   : [model.h]
* Author : Shim KyuHyun
* Date   : 2026/12/14
*
*
* 3DÉÇÉfÉãä«óù
*
* +-------------------------------------+
*/
#pragma once

int LoadModel3D(const char* fileName);
void ReleaseAllModel3D(void);
void DrawModel3D(int modelId, DirectX::XMFLOAT4 color = { 1.0f,1.0f,1.0f,1.0f });


