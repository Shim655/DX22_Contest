/*
* +-------------------------------------+
* File   : [main.cpp]
* Author : Shim KyuHyun
* Date   : 2026/12/04
*
*
* GM22 三校合同 project
* AT12C241_19_沈揆賢
*
* +-------------------------------------+
*/
#include <SDKDDKVer.h> 
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include "directX11.h"
#include "shader.h"
#include "main.h"
#include "keyboard.h"
#include "mouse.h"
#include "texture.h"
#include "sprite.h"
#include "model.h"
#include "text.h"
#include "gameScene.h"
#include "debugScene.h"
#include "editScene.h"
#pragma comment (lib, "winmm.lib")

#ifdef _DEBUG
#pragma comment (lib, "DirectXTKd.lib")
#else
#pragma comment (lib, "DirectXTK.lib")
#endif // _DEBUG



/*------------------------------------------------------------------------------
	ウィンドウ情報
------------------------------------------------------------------------------*/
static constexpr char WINDOW_CLASS[] = "GolfGame"; // メインウィンドウクラス名 
static constexpr char TITLE[] = "ゴルフゲーム";    // タイトルバーのテキスト


/*------------------------------------------------------------------------------
	ウィンドウプロシージャ プロトタイプ宣言
------------------------------------------------------------------------------*/
LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

void Initialize(HWND hWnd);
void Finalize(void);
void Update(void);
void Draw(void);

SCENE g_scene;


int APIENTRY WinMain(_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPSTR lpCmdLine, _In_ int nCmdShow)
{
	/* ウィンドウクラスの登録 */
	WNDCLASSEX wcex{};
	wcex.cbSize = sizeof(WNDCLASSEX);
	wcex.lpfnWndProc = WndProc;
	wcex.hInstance = hInstance;
	wcex.hIcon = LoadIcon(hInstance, IDI_APPLICATION);
	wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wcex.hbrBackground = NULL;
	wcex.lpszMenuName = nullptr; // メニューは作らない 
	wcex.lpszClassName = WINDOW_CLASS;
	wcex.hIconSm = LoadIcon(wcex.hInstance, IDI_APPLICATION);
	RegisterClassEx(&wcex);

	// クライアント領域のサイズを持った矩形 (左からleft, top, right, bottom) 
	RECT windowRect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
	// ウィンドウのスタイル 
	DWORD windowStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX;
	// 指定したクライアント領域を確保するために新たな矩形座標を計算 
	AdjustWindowRect(&windowRect, windowStyle, FALSE);

	// 新たなWindowの矩形座標から幅と?さを算出 
	int windowWidth = windowRect.right - windowRect.left;
	int windowHeight = windowRect.bottom - windowRect.top;

	/* メインウィンドウの作成 */
	HWND hWnd = CreateWindow(WINDOW_CLASS, TITLE, windowStyle, CW_USEDEFAULT, CW_USEDEFAULT, windowWidth, windowHeight, nullptr, nullptr, hInstance, nullptr);


	//初期化処理
	Initialize(hWnd);


	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);

	// 時間計測用
	DWORD dwExecLastTime;
	DWORD dwFPSLastTime;
	DWORD dwCurrentTime;
	DWORD dwFrameCount;

	// フレームカウント初期化
	timeBeginPeriod(1);	// 分解能を設定
	dwExecLastTime = dwFPSLastTime = timeGetTime();	// システム時刻をミリ秒単位で取得
	dwCurrentTime = dwFrameCount = 0;

	/* メッセージループ */
	MSG msg;
	do {
		if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) { // ウィンドウメッセージが来ていたら 
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		else
		{
			dwCurrentTime = timeGetTime();				// システム時刻を取得

			if ((dwCurrentTime - dwFPSLastTime) >= 1000)	// 1秒ごとに実行
			{
#if _DEBUG
				char messageFPS[256];

				sprintf_s(messageFPS, "FPS: %d", dwFrameCount);
				SetWindowText(hWnd, messageFPS);
#endif
				dwFPSLastTime = dwCurrentTime;				// FPSを測定した時刻を保存
				dwFrameCount = 0;							// カウントをクリア
			}

			if ((dwCurrentTime - dwExecLastTime) >= (1000 / 60))	// 1/60秒ごとに実行
			{
				dwExecLastTime = dwCurrentTime;	// 処理した時刻を保存

				Update();			// 更新処理
				Clear();
				Draw();				// 描画処理
				Present();

				dwFrameCount++;		// 処理回数のカウントを加算
			}
		}
	} while (msg.message != WM_QUIT);


	//終了処理
	Finalize();


	return (int)msg.wParam;
}


/*------------------------------------------------------------------------------
	ウィンドウプロシージャ
------------------------------------------------------------------------------*/
LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
	case WM_DESTROY: // ウィンドウの破棄メッセージ 
		PostQuitMessage(0); // WM_QUITメッセージの送信 
		break;

	case WM_KEYDOWN:
		if (wParam == VK_ESCAPE)
		{
			SendMessage(hWnd, WM_CLOSE, 0, 0);
		}
		Keyboard_ProcessMessage(uMsg, wParam, lParam);
		break;

	case WM_ACTIVATEAPP:
	case WM_SYSKEYDOWN:
	case WM_KEYUP:
	case WM_SYSKEYUP:
		Keyboard_ProcessMessage(uMsg, wParam, lParam);
		break;

	case WM_MOUSEMOVE:
	case WM_MOUSEWHEEL:
	case WM_LBUTTONUP:
	case WM_LBUTTONDOWN:
	case WM_LBUTTONDBLCLK:
	case WM_MBUTTONUP:
	case WM_MBUTTONDOWN:
	case WM_MBUTTONDBLCLK:
	case WM_RBUTTONUP:
	case WM_RBUTTONDOWN:
	case WM_RBUTTONDBLCLK:
		Mouse_ProcessMessage(uMsg, wParam, lParam);
		break;

	case WM_CLOSE:
	{
		int ret = MessageBox(hWnd, "終了しますか？", "ゲーム", MB_OKCANCEL);
		if (ret == IDOK)
		{
			DestroyWindow(hWnd);
		}
		break;
	}

	case WM_SETCURSOR:
	{
		if (g_scene == SCENE::GAME || g_scene == SCENE::EDIT)
		{
			if (LOWORD(lParam) == HTCLIENT)
			{
				SetCursor(nullptr);
				return TRUE;
			}
		}

	}

	default:
		// 通常のメッセージ処理はこの関数に任せる
		return DefWindowProc(hWnd, uMsg, wParam, lParam);
	}
	return 0;
}


void Initialize(HWND hWnd)
{
	//COM初期化
	CoInitializeEx(nullptr, COINITBASE_MULTITHREADED);
	//DirectX初期化
	DirectXInitialize(hWnd);
	//シェーダー初期化
	Shader_Initialize(DirectXGetDevice(), DirectXGetDeviceContext());

	srand(timeGetTime());
	InitSprite();
	InitializeTexture();
	InitializeText();
	Keyboard_Initialize();
	Mouse_Initialize();

	g_scene = SCENE::NONE;
	SetScene(SCENE::DEBUG);
	//SetScene(SCENE::GAME);
}


void Finalize(void)
{
	SetScene(SCENE::NONE);

	FinalizeTexture();
	UninitSprite();
	ReleaseAllModel3D();

	//シェーダー終了処理
	Shader_Finalize();

	//DirectX終了処理
	DirectXFinalize();
}

void Update(void)
{
	switch (g_scene)
	{
	case SCENE::NONE:
		break;

	case SCENE::TITLE:
		break;

	case SCENE::GAME:
		GameSceneUpdate();
		break;

	case SCENE::RESULT:
		break;

	case SCENE::DEBUG:
		DebugSceneUpdate();
		break;

	case SCENE::EDIT:
		EditSceneUpdate();
		break;

	default:
		break;
	}

	Keyboard_Update();
	Mouse_Update();
}

void Draw(void)
{
	Shader_Begin();

	switch (g_scene)
	{
	case SCENE::NONE:
		break;

	case SCENE::TITLE:
		break;

	case SCENE::GAME:
		GameSceneDraw();
		break;

	case SCENE::RESULT:
		break;

	case SCENE::DEBUG:
		DebugSceneDraw();
		break;

	case SCENE::EDIT:
		EditSceneDraw();
		break;

	default:
		break;
	}
}


void SetScene(SCENE nextScene)
{
	switch (g_scene)
	{
	case SCENE::NONE:
		break;

	case SCENE::TITLE:
		break;

	case SCENE::GAME:
		GameSceneFinalize();
		break;

	case SCENE::RESULT:
		break;

	case SCENE::DEBUG:
		DebugSceneFinalize();
		break;

	case SCENE::EDIT:
		EditSceneFinalize();
		break;

	default:
		break;
	}

	g_scene = nextScene;

	switch (g_scene)
	{
	case SCENE::NONE:
		break;

	case SCENE::TITLE:
		break;

	case SCENE::GAME:
		GameSceneInitialize();
		break;

	case SCENE::RESULT:
		break;

	case SCENE::DEBUG:
		DebugSceneInitialize();
		break;

	case SCENE::EDIT:
		EditSceneInitialize();
		break;

	default:
		break;
	}
}

SCENE GetScene(void)
{
	return g_scene;
}