#include <functional>
#pragma warning(push)
#pragma warning(disable:4005)
#pragma warning(pop)
#pragma comment (lib,"winmm.lib")

#include "Application.h"

// エントリーポイント
int main(void)
{
#if defined(DEBUG) || defined(_DEBUG)
	_CrtSetDbgFlag(_CrtSetDbgFlag(_CRTDBG_REPORT_FLAG) | _CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

	// アプリケーション実行
	Application::GetInstance().Run();

	return 0;
}