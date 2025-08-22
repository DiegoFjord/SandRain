#ifndef INVENTORY_H
#define INVENTORY_H

#include "block.h"
#include "sprite.h"
#include "worldObjects.h"

void addToInventory(blockObj inventory[], blockObj blockRef);
void renderInventory(sprite& IBlock, Shader IShader, blockObj inventory[], int inventoryPlace);
bool updateInventory(blockObj inventory[], int inventoryPlace);
void setUpInventory(blockObj inventory[], worldObjects& worldInit);
void clearInventory(blockObj inventory[], int inventoryPlace);

#endif
