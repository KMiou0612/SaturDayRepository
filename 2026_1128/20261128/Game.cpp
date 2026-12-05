#include "Game.h"
#include "Config.h"

#include "DxLib.h"

//----------------------------------------
// コンストラクタ
//----------------------------------------
Game::Game()
{
	selectedIndex = 0;

	reveseDrawOrder = false;

	//Zバッファを有効にする
	useZBuffer = true;

	previousTKey = false;
	previousRkey = false;
	previousBkey = false;

	cameraY = Config::CAMERA_Y;
}

//----------------------------------------
// 初期化
//----------------------------------------
void Game::Init()
{
	//Zバッファの設定
	SetUseZBuffer3D(TRUE);
	SetWriteZBuffer3D(TRUE);

	//Cubeを生成
	//赤いCube
	cubes.push_back(
		std::make_shared<Cube>(
			VGet(0.0f, 0.0f, 400.0f),
		Config::CUBE_SIZE, GetColor(255, 0, 0)
		)
	);
	
	//青いCube
	cubes.push_back(
		std::make_shared<Cube>(
			VGet(0.0f, 0.0f, 700.0f),
		Config::CUBE_SIZE, GetColor(0, 0, 255)
		)
	);
	
	//緑のCube
	cubes.push_back(
		std::make_shared<Cube>(
			VGet(0.0f, 0.0f, 700.0f),
		Config::CUBE_SIZE, GetColor(0, 255, 0)
		)
	);

	UpdateCamera();
}

//----------------------------------------
// カメラ更新
//----------------------------------------
void Game::UpdateCamera()
{
	//カメラの位置
	VECTOR cameraPosition = 
	{
		Config::CAMERA_X,
		cameraY,
		Config::CAMERA_Z
	};
	//カメラの方向
	VECTOR targetPosition = 
	{
		Config::TARGET_X,
		cameraY - Config::CAMERA_Y,
		Config::TARGET_Z
	};
	//カメラのY軸をプラス方向として自動算出
	SetCameraPositionAndTarget_UpVecY
	(
		cameraPosition, 
		targetPosition
	);
}

//----------------------------------------
// キー入力
//----------------------------------------
void Game::UpdateInput()
{
	//捜査対象を選択
	if (CheckHitKey(KEY_INPUT_1))
	{
		selectedIndex = 0;
	}
	if (CheckHitKey(KEY_INPUT_2))
	{
		selectedIndex = 1;
	}
	if (CheckHitKey(KEY_INPUT_3))
	{
		selectedIndex = 2;
	}

	//選択中のCube
	std::shared_ptr<Cube> selectedCube = cubes[selectedIndex];
	//ｗ：奥へ移動
	if (CheckHitKey(KEY_INPUT_W))
	{
		selectedCube->Move(0.0f, 0.0f, Config::MOVE_SPEED);
	}
	//Ｓ：手前へ移動
	if (CheckHitKey(KEY_INPUT_S))
	{
		selectedCube->Move(0.0f, 0.0f, -Config::MOVE_SPEED);
	}
	//Ａ：左へ移動
	if (CheckHitKey(KEY_INPUT_A))
	{
		selectedCube->Move(-Config::MOVE_SPEED, 0.0f, 0.0f);
	}
	//Ｄ：右へ移動
	if (CheckHitKey(KEY_INPUT_D))
	{
		selectedCube->Move(Config::MOVE_SPEED, 0.0f, 0.0f);
	}

	//カメラの上下移動
	if (CheckHitKey(KEY_INPUT_UP))
	{
		cameraY += Config::MOVE_SPEED;
	}
	if (CheckHitKey(KEY_INPUT_DOWN))
	{
		cameraY -= Config::MOVE_SPEED;
	}

	//T：描画順を入れ替える
	bool tKey = CheckHitKey(KEY_INPUT_T);

	if (tKey && !previousTKey)
	{
		reveseDrawOrder = !reveseDrawOrder;
	}
	previousTKey = tKey;
	//Ｂ：Zバッファを切り替える
	bool bKey = CheckHitKey(KEY_INPUT_B);

	if (bKey && !previousBkey)
	{
		useZBuffer = !useZBuffer;

		SetUseZBuffer3D(useZBuffer);
		SetWriteZBuffer3D(useZBuffer);
	}

	previousBkey = bKey;

	//R：初期状態に戻す
	bool rKey = CheckHitKey(KEY_INPUT_R);
	if (rKey && !previousRkey)
	{
		ResetObjects();
	}

	previousRkey = rKey;
}

//----------------------------------------
// リセット
//----------------------------------------
void Game::ResetObjects()
{
	for (auto& cube : cubes)
	{
		cube->Reset();
	}

	selectedIndex = 0;
	reveseDrawOrder = false;
	useZBuffer = true;

	SetUseZBuffer3D(TRUE);
	SetWriteZBuffer3D(TRUE);

	cameraY = Config::CAMERA_Y;
}

//----------------------------------------
// 更新
//----------------------------------------
void Game::Update()
{
	UpdateInput();
	UpdateCamera();
}

//----------------------------------------
// Cubeの描画
//----------------------------------------
void Game::DrawObjects()
{
	if (!reveseDrawOrder)
	{
		//通常の描画順
		for (auto& cube : cubes)
		{
			cube->Draw();
		}
	}
	else
	{
		//逆の描画順
		for (int i = static_cast<int>(cubes.size()) - 1; i >= 0; i--)
		{
			cubes[i]->Draw();
		}
	}
}

//----------------------------------------
// 描画
//----------------------------------------
void Game::Draw()
{
	DrawObjects();
}

//----------------------------------------
// ゲーム開始
//----------------------------------------
void Game::Run()
{
	//画面設定

}