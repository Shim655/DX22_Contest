

Texture2D tex : register(t0);
SamplerState samplerState : register(s0);

float4 main(in float4 position : SV_Position,
			in float2 texcoord : TEXCOORD0) : SV_TARGET
{
    //return float4(1.0f, 1.0f, 1.0f, 1.0f);
	return tex.Sample(samplerState, texcoord);//テクスチャー
}