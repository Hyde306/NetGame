#include "expitem.h"
#include "function.h"
#include "map.h"
#include "player.h"

CItemExp::CItemExp(Point p, CMap* _map)
{
    //アイテム画像の設定
    sprite.img = Resource::item_img;
    sprite.cutX = 192;
    sprite.cutY = 0;
    sprite.width = ImgWidth = 32;
    sprite.height = ImgHeight = 32;

    pos = p;
    map = _map;

    //生成時にランダムな方向へ飛び出すように移動ベクトルを設定
    vec.x = Range_Random_Number(-8, 8);
    vec.y = Range_Random_Number(-8, 8);
    //取得時の効果量（経験値）
    value = 1;
    //アイテムの種類設定
    itemNo = ItemNo::EXP;
    //描画順を設定
    pri = 2;
}

int CItemExp::Action(const ObjList& base, ObjList& add_base)
{
    // X方向の移動判定
    Point nextPos = pos;
    nextPos.x += static_cast<int>(vec.x);

    if (map->CanMove(nextPos, ImgWidth, ImgHeight))
    {
        pos.x = nextPos.x;
    }
    else
    {
        vec.x = 0;
    }

    // Y方向の移動判定
    nextPos = pos;
    nextPos.y += static_cast<int>(vec.y);

    if (map->CanMove(nextPos, ImgWidth, ImgHeight))
    {
        pos.y = nextPos.y;
    }
    else
    {
        vec.y = 0;
    }

    // 移動速度を徐々に減速
    vec.x *= 0.9f;
    vec.y *= 0.9f;

    // 一定速度以下になったら停止
    if (abs(vec.x) < 0.1f) vec.x = 0;
    if (abs(vec.y) < 0.1f) vec.y = 0;

    //// プレイヤーとの接触判定
    //for (const auto& obj : base)
    //{
    //    if (obj->ID == (int)ObjID::PLAYER)
    //    {
    //        CPlayer* player =
    //            dynamic_cast<CPlayer*>(obj.get());

    //        if (player != nullptr)
    //        {
    //            float dx = player->pos.x - pos.x;
    //            float dy = player->pos.y - pos.y;

    //            float dist = sqrt(dx * dx + dy * dy);

    //            // 取得範囲
    //            if (dist <= 32.0f)
    //            {
    //                //// 経験値を加算
    //                //player->exp += value;
    //                //GetItem(player);
    //                //// レベルアップ判定
    //                //player->LevelUp();

    //                //// アイテム消滅
    //                //FLAG = false;

    //                break;
    //            }
    //        }
    //    }
    //}

    return 0;
}
void CItemExp::Draw()
{
    Point draw_pos = CameraToScreen(pos, map->camera);
    sprite.Draw(draw_pos.x, draw_pos.y);
}