#pragma once

#include "NormalCard.h"

// [ Card_LDR ] Summary:
// Its Apply() Function: moves the player vertically up several rows.
// Its Card Inputs: The number of Rows (> 0) to move up --> put it as a "data member" and read it in ReadCardInputs()

class Card_LDR : public NormalCard
{
	int rows;

public:
	Card_LDR(const CellPosition & pos);

	void SetRows(int rows); 

	virtual void ReadCardInputs(Grid * pGrid); 

	virtual void Apply(Grid* pGrid, Player* pPlayer); 

	virtual Card* CloneTo(const CellPosition& newPosition) const;

	virtual bool IsValidPosition(const CellPosition& pos) const override;

	virtual void SaveExtras(ofstream& OutFile);

	virtual void Load(ifstream& Infile);
	
	virtual ~Card_LDR();
};