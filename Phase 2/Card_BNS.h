#pragma once
#pragma once

#include "NormalCard.h"

class Card_BNS : public NormalCard
{
    string action;   // lives or health
    int amount;

public:
    Card_BNS(const CellPosition& pos);

    virtual void ReadCardInputs(Grid* pGrid);

    virtual void Apply(Grid* pGrid, Player* pPlayer);

    virtual ~Card_BNS();

    virtual void SaveExtras(ofstream& OutFile);
    virtual void Load(ifstream& InFile);

    virtual Card* CloneTo(const CellPosition& newPosition) const;
};