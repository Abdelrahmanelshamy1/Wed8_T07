#pragma once
#include "Player.h"
#include "CellPosition.h"
#include <string>
using namespace std;


class Card
{
protected:
	CellPosition position; 

	string cardCode;

	int cardID;
	static int nextID;

public:
	Card(const CellPosition & pos); 

	Card(const Card& other);

	CellPosition GetPosition() const;

	void SetCardCode(string ccode);

	string GetCardCode();

	int GetCardID() const;

	void SetCardID(int id);

	virtual Card* CloneTo(const CellPosition& newPosition) const = 0;

	void Draw(Output* pOutput, bool highlighted) const; 


	virtual void ReadCardInputs(Grid * pGrid);   


	virtual bool IsValidPosition(const CellPosition& pos) const;
		
	virtual void Apply(Grid* pGrid, Player* pPlayer) = 0;  
	
	void Save(ofstream& OutFile);	
	virtual void SaveExtras(ofstream& OutFile);
	
	virtual void Load(ifstream& Infile);	
	virtual	color GetCellColor() = 0; 

	virtual ~Card();
};

