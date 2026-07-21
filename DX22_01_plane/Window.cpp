#include <chrono>
#include <thread>
#include "Window.h"
#include "Renderer.h"

#include "debug//imgui//imgui.h"
#include "debug//imgui//imgui_impl_dx11.h"
#include "debug//imgui//imgui_impl_win32.h"

constexpr auto ClassName = TEXT("2025 framework ひな型");     //ウィンドウクラス名
constexpr auto WindowName = TEXT("2025 framework ひな型");    //ウィンドウ名

HINSTANCE   Window::m_hInst;   // インスタンスハンドル
HWND        Window::m_hWnd;    // ウィンドウハンドル
uint32_t    Window::m_Width;   // ウィンドウの横幅
uint32_t    Window::m_Height;  // ウィンドウの縦幅

constexpr uint32_t SCREEN_WIDTH = 1280;     // ウィンドウの幅
constexpr uint32_t SCREEN_HEIGHT = 720;     // ウィンドウの高さ

// 前方宣言
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// コンストラクタ
Window::Window()
{
    m_Height = SCREEN_HEIGHT;
    m_Width = SCREEN_WIDTH;
}

// デストラクタ
Window::~Window()
{
    // ウィンドウの登録を解除
    if (m_hInst != nullptr)
    {
        UnregisterClass(ClassName, m_hInst);
    }

    m_hInst = nullptr;
    m_hWnd = nullptr;
}

// ウィンドウ作成
bool Window::Create()
{
    // インスタンスハンドルを取得
    auto hInst = GetModuleHandle(nullptr);
    if (hInst == nullptr)
    {
        return false;
    }

    // ウィンドウの設定
    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hIcon = LoadIcon(hInst, IDI_APPLICATION);
    wc.hCursor = LoadCursor(hInst, IDC_ARROW);
    wc.hbrBackground = GetSysColorBrush(COLOR_BACKGROUND);
    wc.lpszMenuName = nullptr;
    wc.lpszClassName = ClassName;
    wc.hIconSm = LoadIcon(hInst, IDI_APPLICATION);

    // ウィンドウの登録
    if (!RegisterClassEx(&wc))
    {
        return false;
    }

    // インスタンスハンドル設定
    m_hInst = hInst;

    // ウィンドウのサイズを設定
    RECT rc = {};
    rc.right = static_cast<LONG>(m_Width);
    rc.bottom = static_cast<LONG>(m_Height);

    // ウィンドウサイズを調整
    auto style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU;
    AdjustWindowRect(&rc, style, FALSE);

    // ウィンドウを生成
    m_hWnd = CreateWindowEx(
        0,
        // WS_EX_TOPMOST,
        ClassName,
        WindowName,
        style,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        rc.right - rc.left,
        rc.bottom - rc.top,
        nullptr,
        nullptr,
        m_hInst,
        nullptr);

    if (m_hWnd == nullptr)
    {
        return false;
    }

    // ウィンドウを表示
    ShowWindow(m_hWnd, SW_SHOWNORMAL);

    // ウィンドウを更新
    UpdateWindow(m_hWnd);

    // ウィンドウにフォーカスを設定
    SetFocus(m_hWnd);

    // 正常終了
    return true;
}

// ウィンドウプロシージャ
LRESULT CALLBACK Window::WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    // imguiをマウスで操作できるようにする
    if (ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam))
        return 0;

    static bool isFullscreen = false;
    static bool isMessageBoxShowed = false;
    switch (uMsg)
    {
    case WM_DESTROY:// ウィンドウ破棄のメッセージ
        PostQuitMessage(0);// 「WM_QUIT」メッセージを送る　→　アプリ終了
        break;

    case WM_CLOSE:  // 「x」ボタンが押されたら
    {
        DestroyWindow(hWnd);  // 「WM_DESTROY」メッセージを送る
    }
    break;

    case WM_KEYDOWN:    // キー入力があったメッセージ
        if (LOWORD(wParam) == VK_ESCAPE)
        {
            // 入力されたキーがESCAPEなら
            PostMessage(hWnd, WM_CLOSE, wParam, lParam);// 「WM_CLOSE」を送る
        }

        else if (LOWORD(wParam) == VK_F11)
        {
            isFullscreen = !isFullscreen;
            if (isFullscreen) {
                // 疑似フルスクリーンモードに変更
                SetWindowLongPtr(hWnd, GWL_STYLE, WS_POPUP | WS_MINIMIZEBOX); // ウィンドウ枠を削除
                // ディスプレイ解像度を取得
                int screenWidth = GetSystemMetrics(SM_CXSCREEN);
                int screenHeight = GetSystemMetrics(SM_CYSCREEN);
                SetWindowPos(hWnd, HWND_TOP, 0, 0, screenWidth, screenHeight, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
            }
            else {
                // 通常ウィンドウに戻す
                SetWindowLongPtr(hWnd, GWL_STYLE, WS_OVERLAPPEDWINDOW); // ウィンドウ枠を戻す
                SetWindowPos(hWnd, HWND_TOP, 100, 100, m_Width, m_Height, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
            }
        }
        break;

    case WM_ACTIVATE:
        if (wParam == WA_INACTIVE) {
            // フルスクリーン表示かつメッセージボックス非表示なら
            if (isFullscreen && !isMessageBoxShowed)
            {
                // ウインドウを最小化する（タスク切替時に背後に残る問題対策）
                ShowWindow(hWnd, SW_MINIMIZE);
            }
        }
        // 標準挙動を実行
        return DefWindowProc(hWnd, uMsg, wParam, lParam);

    case WM_SIZE: //ウィンドウサイズに変更があったメッセージ

        if (wParam != SIZE_MINIMIZED)
        {
            int width = LOWORD(lParam);     // 横幅
            int height = HIWORD(lParam);    // 縦幅
            Renderer::ResizeWindow(width, height);
        }
        break;

    default:
        // 受け取ったメッセージに対してデフォルトの処理を実行
        return DefWindowProc(hWnd, uMsg, wParam, lParam);
        break;
    }

    return 0;
}