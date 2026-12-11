#pragma once
#include "NormalCard.h"

// [ Card_MOV ] Summary:
// Its Apply() Function: moves the player by the dice number he just rolled.
// Its Card Inputs: the direction (forward or backward) --> "forward" data member, read in ReadCardInputs()

class Card_MOV : public NormalCard
{
	bool forward; // true = forward, false = backward

public:
	Card_MOV(const CellPosition& pos);

	virtual void ReadCardInputs(Grid* pGrid);

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	virtual Card* CloneTo(const CellPosition& newPosition) const;

	virtual void SaveExtras(ofstream& OutFile);

	virtual void Load(ifstream& Infile);

	virtual ~Card_MOV(void);
};