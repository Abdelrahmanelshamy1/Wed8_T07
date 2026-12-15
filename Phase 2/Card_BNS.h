#pragma once

#include "NormalCard.h"

class Card_BNS : public NormalCard
{
    bool givesLives; // true: lives, false: health
    int amount;

public:
    Card_BNS(const CellPosition& pos);
    virtual void ReadCardInputs(Grid* pGrid);
    virtual void Apply(Grid* pGrid, Player* pPlayer);
    virtual Card* CloneTo(const CellPosition& newPosition) const override;
    virtual void SaveExtras(ofstream& OutFile) override;
    virtual void Load(ifstream& Infile) override;
    virtual ~Card_BNS();
};
