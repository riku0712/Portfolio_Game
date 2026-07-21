#include <chrono>
#include <thread>
#include "Application.h"
#include "Window.h"
#include "Game.h"
#include "TimeManager.h"

// コンストラクタ
Application::Application()
{ 
    timeBeginPeriod(1); //タイマー精度を1ミリ秒に設定
}

// デストラクタ
Application::~Application()
{ 
    timeEndPeriod(1); // タイマー精度を元に戻す
}

// 実行
void Application::Run()
{
    // ウィンドウを初期化
    bool okfg = Window::GetInstance().Create();
    if (okfg) { MainLoop(); }
}

// メインループ
void Application::MainLoop()
{
    MSG msg = {};

    Game::GetInstance().Init(); // ゲーム初期化

   // ゲームループ
   while (1)
   {
       // 新たにメッセージがあれば
       if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
       {
           // ウィンドウプロシージャにメッセージを送る
           TranslateMessage(&msg);
           DispatchMessage(&msg);

           // 「WM_QUIT」メッセージを受け取ったらループを抜ける
           if (msg.message == WM_QUIT) {
               break;
           }
       }
        else
       {
           TimeManager::GetInstance().Run();

           // FPSにあわせてゲームの更新、描画を行う
           bool IsProcessing = TimeManager::GetInstance().GetIsProcessing();
           if (IsProcessing)
           {
               // 時間が停止しているならば、すべての更新を行わない（現状）
               bool IsTimeStop = TimeManager::GetInstance().IsTimeStop();
               if (!IsTimeStop)
               {
                   Game::GetInstance().Update();    // ゲーム更新
               }
               Game::GetInstance().Draw();      // ゲーム描画
           }
        }
    }
   Game::GetInstance().Uninit();    // ゲーム終了処理
}