#pragma once 

#include "UI_Info.h"
#include "CellPosition.h"

// Class forward declarations (their #include is in the .cpp file)
class Grid;
class Output;
class Card;
class Player;

class Cell
{
	const CellPosition position;	

	Card * pCard;       
	                  
	bool highlighted;  

public:

	Cell(const CellPosition & pos); 
	Cell(int v, int h);		       


	CellPosition GetCellPosition() const;  
	
	bool SetCard(Card * pGObj);	

	Card * GetCard() const;
	void SetHighlight(bool isHighlighted);
	

	void Draw(Output* pOutput) const;	
};

