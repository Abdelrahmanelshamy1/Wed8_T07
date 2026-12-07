#pragma once

#include "NormalCard.h"

class Card_SNK : public NormalCard
{
    int rows;   

public:
    Card_SNK(const CellPosition& pos);

    void SetRows(int rows);

    virtual void ReadCardInputs(Grid* pGrid);

    virtual void Apply(Grid* pGrid, Player* pPlayer);

    virtual ~Card_SNK();
};