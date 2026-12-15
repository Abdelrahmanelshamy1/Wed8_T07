#pragma once

#include "NormalCard.h"

// [ Card_LDR ] Summary:
// Its Apply() Function: moves the player vertically up several rows.
// Its Card Inputs: The number of Rows (> 0) to move up --> put it as a "data member" and read it in ReadCardInputs()

class Card_LDR : public NormalCard
{
	// Card_LDR Inputs:
	int rows; // the number of rows to move up

public:
	Card_LDR(const CellPosition & pos); // A Constructor takes card position

	void SetRows(int rows); // A setter for the number of rows for any validations

	virtual void ReadCardInputs(Grid * pGrid); // Reads the card inputs of Card_LDR which is: "rows", which should be read in "design-mode"

	virtual void Apply(Grid* pGrid, Player* pPlayer); // Applies the effect of Card_LDR on the passed Player in "play-mode"
	                                                  // by moving him up the number of "rows"

	virtual Card* CloneTo(const CellPosition& newPosition) const;

	virtual bool IsValidPosition(const CellPosition& pos) const override;

	virtual void SaveExtras(ofstream& OutFile);

	virtual void Load(ifstream& Infile);
	
	virtual ~Card_LDR(); // A Virtual Destructor
};

