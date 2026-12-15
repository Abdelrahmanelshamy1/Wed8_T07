#pragma once
#include "Card.h"

class NormalCard :	public Card
{

public:

	NormalCard(const CellPosition & pos);

	virtual	color GetCellColor(); 

	virtual ~NormalCard();
};

