#include "itemKey.h"
#include "map.h"
#include "player.h"
#include "function.h"

//コンストラクタ
CItemKey::CItemKey(Point _pos, CMap* _map)
{
	//鍵画像を読み込む（最初の1回だけ）
	static int keyImage = LoadGraph("image\\key.png");
	sprite.img = keyImage;

	//画像サイズ設定（32×32）
	sprite.width = CHIP_SIZE_X;
	sprite.height = CHIP_SIZE_Y;

	//鍵の中心座標を設定
	pos.x = _pos.x + CHIP_SIZE_X / 2;
	pos.y = _pos.y + CHIP_SIZE_Y / 2;

	//マップ情報を保存
	map = _map;

	//オブジェクトID
	ID = 4;
}

//オブジェクト更新
int CItemKey::Action(const ObjList& base, ObjList& add_base)
{
	//すでに鍵を持っている場合は取得できない
	if (map->keyObtained)
		return 0;

	//プレイヤーとの当たり判定
	for (const auto& obj : base)
	{
		//プレイヤーだけを判定する
		if (obj->ID == (int)ObjID::PLAYER)
		{
			CPlayer* player = dynamic_cast<CPlayer*>(obj.get());

			if (player != nullptr)
			{
				//プレイヤーと鍵の距離を計算
				float dx = player->pos.x - pos.x;
				float dy = player->pos.y - pos.y;

				//鍵との距離が32以内なら取得
				if (dx * dx + dy * dy <= 32.0f * 32.0f)
				{
					//鍵を取得した状態にする
					map->keyObtained = true;

					//鍵の再出現処理用に取得状態を記録
					map->keyTaken = true;

					//拾った鍵の位置を保存（マップチップ座標）
					map->keyPosition.x = (pos.x - CHIP_SIZE_X / 2) / CHIP_SIZE_X;
					map->keyPosition.y = (pos.y - CHIP_SIZE_Y / 2) / CHIP_SIZE_Y;

					//鍵を取得した時間を記録
					map->keyGetTime = GetNowCount();

					//鍵アイテムを消す
					FLAG = false;

					break;
				}
			}
		}
	}

	return 0;
}

//鍵の描画
void CItemKey::Draw()
{
	int drawX = pos.x - CHIP_SIZE_X / 2 - map->camera.x;
	int drawY = pos.y - CHIP_SIZE_Y / 2 - map->camera.y;

	DrawExtendGraph(
		drawX,
		drawY,
		drawX + 64,
		drawY + 64,
		sprite.img,
		TRUE
	);
}