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
	const CellPosition position;	// the cell position (vCell and hCell) --> will not change after the Cell is constructed

	Card * pCard;       // a pointer to the Card existing in the Cell (if any)
	                    // if no Card in this Cell, pCard should be NULL
	bool highlighted;   // whether the cell is highlighted or not

public:

	Cell(const CellPosition & pos); // A constructor initializes the cell position with the passed CellPosition

	Cell(int v, int h);		        // A constructor initializes the cell position with the passed vCell and hCell

	// ======= Setters and Getters Functions ======= 

	CellPosition GetCellPosition() const;   // A getter for the "position" data member
	
	bool SetCard(Card * pGObj);	// A setter for pCard of the cell
	                            // If the cell already contains a card, it does NOT add the object and returns false 

	Card * GetCard() const; // A getter for pCard of the cell
	void SetHighlight(bool isHighlighted);
	
	// ======= Drawing Functions ======= 

	void Draw(Output* pOutput) const;	// Draws the Cell either has Card or No Card 

};

