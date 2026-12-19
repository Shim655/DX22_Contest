
//定数バッファ
//float4x4 mtx;

cbuffer MatrixBuffer : register(b0)
{
    float4x4 World;
    float4x4 WVP;
}


//頂点シェーダ
float4 main(in float4 position : POSITION0,
			in float4 normal : NORMAL0, //ノーマルゼロ
			in float2 texcoord : TEXCOORD0,
			in float4 color : COLOR0,
			out float4 outNormal : NORMAL0,
			out float2 outTexcoord : TEXCOORD0,
			out float4 outColor : COLOR0,
            out float3 outWorldPosition : POSITION1) : SV_Position
{
	//法線ベクトルの場合はw=0.0
    normal.w = 0.0;
    outNormal = mul(normal, World);
    outTexcoord = texcoord;
    outColor = color;
    outWorldPosition = mul(position, World).xyz;
    return mul(position, WVP);
}