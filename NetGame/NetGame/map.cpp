#include <sstream>
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include "map.h"
#include "function.h"
#include "spawnPoint.h"
#include "player.h"

//文字分割関数
vector<string> split(string& input, char delimiter)
{
	istringstream stream(input);
	string field;
	vector<string> result;
	while (getline(stream, field, delimiter)) {
		result.push_back(field);
	}
	return result;
}

//コンストラクタ
CMap::CMap() {
	//マップチップ画像
	img = Resource::map_img;

	//マップ配列初期化
	for (int y = 0; y < MAP_CHIP_Y; y++) {
		for (int x = 0; x < MAP_CHIP_X; x++) {
			map[y][x] = -1;
		}
	}

	//カメラ座標初期位置
	camera.x = 0;
	camera.y = 0;

	//マップデータ読み込み(後でメンバー関数化）
	int stage = 1;
	ifstream fp("image\\map_test.txt");
	string str;

	if (!fp.fail()) {
		while (getline(fp, str)) {
			if (str[0] == '@') {
				str.erase(str.begin());//@を削除
				int num = atoi(str.c_str());//int型に変換
				if (stage == num) {
					//ステージデータ読み込み
					for (int y = 0; y < MAP_CHIP_Y; y++) {
						getline(fp, str);
						vector<string> strv = split(str, ',');
						for (int x = 0; x < MAP_CHIP_X; x++) {
							map[y][x] = stoi(strv.at(x));
						}
					}
					break;
				}
			}
		}
		fp.close();
	}
}

//特殊ブロック生成
void CMap::Map_Create(ObjList& base) {
	for (int y = 0; y < MAP_CHIP_Y; y++) {
		for (int x = 0; x < MAP_CHIP_X; x++) {

			// 通常敵スポーンポイント
			if (map[y][x] == 30) {
				Point p{ x * CHIP_SIZE_X, y * CHIP_SIZE_Y };
				base.push_back(
					make_unique<CSpawnPoint>(p, 0, this)
				);
			}

			// ボス敵スポーンポイント
			else if (map[y][x] == 32) {
				Point p{ x * CHIP_SIZE_X, y * CHIP_SIZE_Y };
				base.push_back(
					make_unique<CSpawnPoint>(p, 1, this)
				);
			}
		}
	}
}

//マップ更新
void CMap::Map_Update(const ObjList& base, ObjList& add_base)
{
	//プレイヤーの位置情報保存
	Point p = Get_Point(base, (int)ObjID::PLAYER);

	//扉が開いてから何秒経過したかチェック
	if (doorOpen && GetNowCount() - doorOpenTime >= DOOR_OPEN_TIME)
	{
		// 扉を閉じる
		for (int y = 0; y < MAP_CHIP_Y; y++)
		{
			for (int x = 0; x < MAP_CHIP_X; x++)
			{
				if (map[y][x] == 33) map[y][x] = 14;
				else if (map[y][x] == 34) map[y][x] = 15;
				else if (map[y][x] == 35) map[y][x] = 16;
				else if (map[y][x] == 36) map[y][x] = 17;
			}
		}

		//扉の中にいるプレイヤーを外に押し出す
		for (const auto& obj : base)
		{
			if (obj->ID == (int)ObjID::PLAYER)
			{
				CPlayer* player = dynamic_cast<CPlayer*>(obj.get());

				if (player != nullptr)
				{
					Point originalPos = player->pos;
					bool pushed = false;

					// 左右上下の順番で近い場所を探す
					for (int distance = 1; distance <= CHIP_SIZE_X * 2; distance++)
					{
						Point checkPos = originalPos;

						// 左
						checkPos.x = originalPos.x - distance;
						if (CanMove(checkPos, player->ImgWidth, player->ImgHeight))
						{
							player->pos = checkPos;
							pushed = true;
							break;
						}

						// 右
						checkPos = originalPos;
						checkPos.x = originalPos.x + distance;
						if (CanMove(checkPos, player->ImgWidth, player->ImgHeight))
						{
							player->pos = checkPos;
							pushed = true;
							break;
						}

						// 上
						checkPos = originalPos;
						checkPos.y = originalPos.y - distance;
						if (CanMove(checkPos, player->ImgWidth, player->ImgHeight))
						{
							player->pos = checkPos;
							pushed = true;
							break;
						}

						// 下
						checkPos = originalPos;
						checkPos.y = originalPos.y + distance;
						if (CanMove(checkPos, player->ImgWidth, player->ImgHeight))
						{
							player->pos = checkPos;
							pushed = true;
							break;
						}
					}
				}

				break;
			}
		}

		//取得した鍵を元の場所に戻す
		if (obtainedKeyPosition.x != -1 && obtainedKeyPosition.y != -1)
		{
			map[(int)obtainedKeyPosition.y][(int)obtainedKeyPosition.x] = 31;
			obtainedKeyPosition = { -1, -1 };
		}

		// 扉を閉じた状態にする
		doorOpen = false;
	}


	//カメラ座標の計算
	float tx = p.x - DRAW_WIDTH / 2;
	float ty = p.y - DRAW_HEIGHT / 2;
	camera.x += (tx - camera.x) * 0.1f;
	camera.y += (ty - camera.y) * 0.1f;

	//カメラ領域判定
	if (camera.x <= CAMERA_INIT.x) camera.x = CAMERA_INIT.x;
	if (camera.y <= CAMERA_INIT.y) camera.y = CAMERA_INIT.y;
	if (camera.x >= CAMERA_END.x) camera.x = CAMERA_END.x;
	if (camera.y >= CAMERA_END.y) camera.y = CAMERA_END.y;

	//描画開始する配列の位置
	BaseChipNoX = (camera.x) / CHIP_SIZE_X;
	BaseChipNoY = (camera.y) / CHIP_SIZE_Y;

	//描画するチップ数（画面端の欠け防止のため2チップ分余裕を持たせる）
	ChipNumX = DRAW_WIDTH / CHIP_SIZE_X + 2;
	ChipNumY = DRAW_HEIGHT / CHIP_SIZE_Y + 2;

	// 鍵取得判定
	//鍵を持っていない場合だけ取得できる
	if (!keyObtained && !doorOpen)
	{
		for (int y = 0; y < MAP_CHIP_Y; y++) {
			for (int x = 0; x < MAP_CHIP_X; x++) {

				if (map[y][x] == 31) {

					// 鍵の中心座標
					float keyX = x * CHIP_SIZE_X + CHIP_SIZE_X / 2;
					float keyY = y * CHIP_SIZE_Y + CHIP_SIZE_Y / 2;

					float dx = p.x - keyX;
					float dy = p.y - keyY;

					// プレイヤーが鍵に触れた場合
					if (dx * dx + dy * dy <= 32.0f * 32.0f) {

						// 鍵を消す
						map[y][x] = 0;

						// 鍵を所持状態にする
						keyObtained = true;

						//取得した鍵の位置を保存
						obtainedKeyPosition = { (float)x, (float)y };

						break;
					}
				}
			}

			if (keyObtained) break;
		}
	}
}


//移動可能かチェック(移動後の座標,判定横幅,判定立幅)
bool CMap::CanMove(Point p, int width, int height) {
	//座標を左上規準に修正
	p.x = p.x - width / 2;
	p.y = p.y - height / 2;

	//判定する４隅の座標
	Point ver[4]{
		{ p.x / CHIP_SIZE_X ,p.y / CHIP_SIZE_Y },
		{ (p.x + width - 1) / CHIP_SIZE_X,p.y / CHIP_SIZE_Y },
		{ (p.x + width - 1) / CHIP_SIZE_X,(p.y + height - 1) / CHIP_SIZE_Y },
		{ p.x / CHIP_SIZE_X ,(p.y + height - 1) / CHIP_SIZE_Y }
	};

	//四隅チェック
	for (int i = 0; i < 4; i++) {
		int x = (int)ver[i].x;
		int y = (int)ver[i].y;
		//配列範囲チェック
		if (x < 0 || x >= MAP_CHIP_X ||
			y < 0 || y >= MAP_CHIP_Y)
			return false;

		// マップチップ取得
		int chip = map[y][x];

		// 鍵を持っていて閉じた扉に接触した場合
		if (chip >= 14 && chip <= 17 && keyObtained)
		{
			OpenDoor();
			chip = map[y][x];
		}

		// 壁判定
		if (IsWall(chip)) return false;
	}

	return true;
}

//指定したマップチップが壁かどうかを判定
bool CMap::IsWall(int chip)
{
	return (chip != 0 && chip != 1 && chip != 10 && chip != 11 &&
		chip != 26 && chip != 27 &&
		chip != 30 && chip != 31 &&
		chip != 37 && chip != 38 && chip != 39
		&& chip != 15 && chip != 16
		&& chip != 17 && chip != 14
		&& chip != 8);
}

void CMap::OpenDoor()
{
	if (!keyObtained)
		return;

	//扉が開いている状態にする
	doorOpen = true;

	//扉を開いた時間を記録
	doorOpenTime = GetNowCount();

	for (int y = 0; y < MAP_CHIP_Y; y++)
	{
		for (int x = 0; x < MAP_CHIP_X; x++)
		{
			if (map[y][x] == 14) map[y][x] = 33;
			else if (map[y][x] == 15) map[y][x] = 34;
			else if (map[y][x] == 16) map[y][x] = 35;
			else if (map[y][x] == 17) map[y][x] = 36;
		}
	}

	// 鍵を使用済みにする
	keyObtained = false;
}


//マップ描画
void CMap::Draw()
{
	for (int y = BaseChipNoY; y < BaseChipNoY + ChipNumY; y++)
	{
		for (int x = BaseChipNoX; x < BaseChipNoX + ChipNumX; x++)
		{
			int chip = map[y][x];

			int drawX = x * CHIP_SIZE_X - camera.x;
			int drawY = y * CHIP_SIZE_Y - camera.y;
			
				// 通常のマップチップ
				DrawRectGraph(
					drawX, drawY,
					(chip % 10) * CHIP_SIZE_X,
					(chip / 10) * CHIP_SIZE_Y,
					CHIP_SIZE_X, CHIP_SIZE_Y,
					img, TRUE, FALSE
				);
			
		}
	}
}