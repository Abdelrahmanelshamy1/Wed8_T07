#pragma once
#pragma once

#include "NormalCard.h"
#include <string>

using namespace std;

class Card_DIC : public NormalCard
{
private:
	string action;

public:
	Card_DIC(const CellPosition& pos);

	Card* CloneTo(const CellPosition& newPosition) const;

	virtual ~Card_DIC(void);

	void ReadCardInputs(Grid* pGrid);

	void Apply(Grid* pGrid, Player* pPlayer);

	void SaveExtras(ofstream& OutFile);

	void Load(ifstream& Infile);
};