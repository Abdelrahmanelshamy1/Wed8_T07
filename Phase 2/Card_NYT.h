#pragma once
#pragma once

#include "ChessCard.h"

class Card_NYT : public ChessCard
{
public:
    Card_NYT(const CellPosition& pos);

    virtual bool IsInRange(const CellPosition& pos) const;

    virtual void ReadCardInputs(Grid* pGrid);

    virtual void Apply(Grid* pGrid, Player* pPlayer);

    virtual ~Card_NYT();
};