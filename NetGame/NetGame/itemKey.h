#pragma once
#include "objBase.h"

class CMap;

class CItemKey : public BaseVector
{
public:
	CItemKey(Point, CMap*);

	int Action(const ObjList&, ObjList&);
	void Draw();

private:
	CMap* map = nullptr;
};