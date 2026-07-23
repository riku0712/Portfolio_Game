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

    Game game;
    game.Init(); // ゲーム初期化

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
               bool IsTimeStop = TimeManager::GetInstance().IsTimeStop();
               if (!IsTimeStop)
               {
                   game.Update();       // ゲーム更新
               }
               game.NonStopUpdate();    // 時間停止の影響を受けない更新
               if (!IsTimeStop)
               {
                   game.LateUpdate();   // ゲームの更新後に更新
               }
               game.Draw();      // ゲーム描画
           }
        }
    }
   game.Uninit();    // ゲーム終了処理
}