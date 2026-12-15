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

    virtual Card* CloneTo(const CellPosition& newPosition) const;

    virtual bool IsValidPosition(const CellPosition& pos) const override;

    virtual void SaveExtras(ofstream& OutFile);

    virtual void Load(ifstream& Infile);

    virtual ~Card_SNK();
};