#pragma once
#include <d3d11.h>  // DirectX11を使うためのヘッダーファイル
#include <DirectXMath.h> // DirextXの数学関連のヘッダーファイル

#include <Xinput.h> //	XInputを使うためのヘッダーファイル
#pragma comment (lib, "xinput.lib") //	XInputを使うために必要

#define XINPUT_A              0x1000
#define XINPUT_B              0x2000
#define XINPUT_X              0x4000
#define XINPUT_Y              0x8000
#define XINPUT_UP             0x0001
#define XINPUT_DOWN           0x0002
#define XINPUT_LEFT           0x0004
#define XINPUT_RIGHT          0x0008
#define XINPUT_START          0x0010
#define XINPUT_BACK           0x0020
#define XINPUT_LEFT_THUMB     0x0040 //左スティック押し込み
#define XINPUT_RIGHT_THUMB    0x0080 //右スティック押し込み
#define XINPUT_LEFT_SHOULDER  0x0100 //L
#define XINPUT_RIGHT_SHOULDER 0x0200 //R

class Input {
public:
	Input(const Input&) = delete;
	Input& operator=(const Input&) = delete;
	static Input& GetInstance()
	{
		static Input instance;
		return instance;
	}

	void Update(); //更新
	void Release(); //解放

	// キー入力
	bool GetKeyPress(int key);   //	プレス(押している間ずっと)
	bool GetKeyTrigger(int key); //	トリガー(押し始めた時)
	bool GetKeyRelease(int key); //	リリース(押し終わった時)

	// カーソルの移動量取得
	DirectX::XMINT2 GetCursorMovingDistance();
	// カーソルが固定されているかどうか取得
	bool GetCursorFixed();
	// カーソルを固定するかどうか
	void IsCursorFixed(const bool);

	// アナログスティック(コントローラー)
	DirectX::XMFLOAT2 GetLeftAnalogStick(void);
	DirectX::XMFLOAT2 GetRightAnalogStick(void);

	// トリガー(コントローラー)
	float GetLeftTrigger(void);
	float GetRightTrigger(void);

	// ボタン入力(コントローラー)
	bool GetButtonPress(WORD btn);   //	プレス(押している間ずっと)
	bool GetButtonTrigger(WORD btn); //	トリガー(押し始めた時)
	bool GetButtonRelease(WORD btn); //	リリース(押し終わった時)

	// 振動(コントローラー)
	//	flame：振動を継続する時間(単位：フレーム)
	//	power：振動の強さ(0～1)
	void SetVibration(int frame = 1, float powor = 1);

private:
	Input();

	// キー入力情報を保存する変数
	BYTE keyState[256];
	BYTE keyState_old[256];

	// カーソルの座標を保存する変数
	POINT cursorCenter = { 0, 0 };
	POINT cursorPosition = { 0, 0 };
	// カーソルの座標を固定するかどうか
	bool cursorFixed = false;
	bool cursorFixed_old = false;

	// コントローラー入力情報を保存する変数
	XINPUT_STATE controllerState;
	XINPUT_STATE controllerState_old;

	int VibrationTime; //振動継続時間をカウントする変数
};

