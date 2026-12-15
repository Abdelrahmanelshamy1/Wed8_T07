#pragma once
#include "NormalCard.h"
class Card_CEL : public NormalCard
{
	CellPosition destinationCell;

public:
	Card_CEL(const CellPosition& pos);

	virtual void ReadCardInputs(Grid* pGrid);

	virtual void Apply(Grid* pGrid, Player* pPlayer);
	
	virtual Card* CloneTo(const CellPosition& newPosition) const;
	
	virtual void SaveExtras(ofstream& OutFile);

	virtual bool IsValidPosition(const CellPosition& pos) const override;

	virtual void Load(ifstream& Infile);

	virtual ~Card_CEL();
};