#pragma once

#include "NormalCard.h"

class Card_DIC : public NormalCard
{
    bool extraRoll; // true: grant an extra roll, false: skip next roll

public:
    Card_DIC(const CellPosition& pos);
    virtual Card* CloneTo(const CellPosition& newPosition) const override;
    virtual void ReadCardInputs(Grid* pGrid) override ;
    virtual void Apply(Grid* pGrid, Player* pPlayer)override;
    virtual void SaveExtras(ofstream& OutFile) override;
    virtual void Load(ifstream& Infile) override;
    virtual ~Card_DIC();
};
