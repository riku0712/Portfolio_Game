#pragma once
// Applicationクラス
// メインループを管理する
class Application
{
public:
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;
    static Application& GetInstance()
    {
        static Application instance;
        return instance;
    }

    void Run();

private:
    Application();
    ~Application();

    void MainLoop();    // メインループ
};