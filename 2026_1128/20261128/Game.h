#pragma once
#include <memory>
#include <vector>

#include "Cube.h"
class Game
{
private:
	//複数のCubeを共有ポインタで管理する
	std::vector<std::shared_ptr<Cube>> cubes;

	int selectedIndex;
	
	bool reveseDrawOrder;

	bool previousTKey;

	bool previousRkey;

	float cameraY;

	void Init();

	void Updata();

	void Draw();

	void UpdateInput();

	void UpdateCamera();

	void DrawPbjects();

	void DrawUI();

	void RestObjects();

public:
	Game();

	void Run();
};

