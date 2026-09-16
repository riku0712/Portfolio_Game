#pragma once
#include <d3d11.h>
#include "Singleton.h"

//
// ウィンドウクラス
//

// ウィンドウの生成、メッセージループを管理する。

// 機能
// ・

class Window
{
    SINGLETON(Window)
public:
    bool Create();    // ウィンドウ作成

    // 幅を取得
    uint32_t GetWidth() const{
        return m_Width;
    }

    // 高さを取得
    uint32_t GetHeight() const{
        return m_Height;
    }

    // ウインドウハンドルを返す
    HWND GetWindow() const{
        return m_hWnd;
    }

private:
    Window();
    ~Window();

    static HINSTANCE m_hInst;   // インスタンスハンドル
    static HWND m_hWnd;         // ウィンドウハンドル
    static uint32_t m_Width;    // ウィンドウの横幅
    static uint32_t m_Height;   // ウィンドウの縦幅

    // ウィンドウプロシージャ
    static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp);
};
