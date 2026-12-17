#pragma once
#include "objBase.h"
#include <vector>

class CMap {
public:
	//マップチップ数
	static constexpr int MAP_CHIP_X = 256;//256
	static constexpr int MAP_CHIP_Y = 88;//88
	//マップサイズ
	static constexpr int MAP_SIZE_X = CHIP_SIZE_X * MAP_CHIP_X;
	static constexpr int MAP_SIZE_Y = CHIP_SIZE_Y * MAP_CHIP_Y;
	//描画チップ数
	static constexpr int DRAW_CHIP_X = 14;
	static constexpr int DRAW_CHIP_Y = 12;
	//描画サイズ
	static constexpr int DRAW_WIDTH = DRAW_CHIP_X * CHIP_SIZE_X;
	static constexpr int DRAW_HEIGHT = DRAW_CHIP_Y * CHIP_SIZE_Y;
	//カメラの限界位置
	static constexpr Point CAMERA_INIT{ 0, 0 };
	static constexpr Point CAMERA_END{ MAP_CHIP_X * CHIP_SIZE_X - DRAW_WIDTH,MAP_CHIP_Y * CHIP_SIZE_Y - DRAW_HEIGHT };

	CMap();
	~CMap() { DeleteGraph(img); }

	int img{ -1 };
	//マップデータ
	int map[MAP_CHIP_Y][MAP_CHIP_X]{ 0 };

	//マップ更新処理
	void Map_Update(const ObjList&, ObjList&);
	void Map_Create(ObjList&);//特殊ブロック生成
	void Draw();

	bool keyObtained = false;

	// 鍵が取得されているか
	bool keyTaken = false;

	// 鍵を取得した時間
	int keyGetTime = 0;

	// 鍵の再出現時間
	static constexpr int KEY_RESPAWN_TIME = 5000;

	// 鍵の元のマップ位置
	Point keyPosition{ -1, -1 };

	// 鍵を取得したときに扉を開く
	void OpenDoor();

	//取得した鍵の位置
	Point obtainedKeyPosition{ -1, -1 };

	//扉が開いている状態
	bool doorOpen = false;

	//扉が開いた時間
	int doorOpenTime = 0;

	//扉が開いている時間
	static constexpr int DOOR_OPEN_TIME = 5000;

	//移動可能かチェック(位置情報, width, height)
	bool CanMove(Point, int, int);
	//指定したマップチップが壁かどうかを判定
	bool IsWall(int);

	//スクリーン座標
	Point screen_pos{ 0,0 };
	//カメラ座標
	Point camera{ 0,0 };

	//更新処理
	int BaseChipNoX{ 0 };//描画する左上のチップ番号(配列の添え字）
	int BaseChipNoY{ 0 };//描画する左上のチップ番号(配列の添え字）
	int ChipNumX{ 0 };//描画するチップ数X
	int ChipNumY{ 0 };//描画するチップ数Y
};