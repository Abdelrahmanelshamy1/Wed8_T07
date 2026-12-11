#pragma once
#include "NormalCard.h"

#pragma once

#include "NormalCard.h"

// [ Card_CRD ] Summary:
// Its Apply() Function: moves the player to the nearest next or previous card.
// Its Card Inputs: the direction (next or previous) --> "goNext" data member, read in ReadCardInputs()

class Card_CRD : public NormalCard
{
	bool goNext; // true = next card, false = previous card

public:
	Card_CRD(const CellPosition& pos);

	virtual void ReadCardInputs(Grid* pGrid);

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	virtual Card* CloneTo(const CellPosition& newPosition) const;

	virtual void SaveExtras(ofstream& OutFile);

	virtual void Load(ifstream& Infile);

	virtual ~Card_CRD(void);
};