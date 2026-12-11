#include "Card.h"
#include <fstream>

using namespace std;

int Card::nextID = 0;

Card::Card(const CellPosition & pos) // sets the cell position of the Card
{
	position = pos; // Sets Position
	nextID += 1;
	cardID = nextID;

}
Card::Card(const Card& other)
{
	position = other.position;
	cardCode = other.cardCode;
	nextID++;
	cardID = nextID;
}

CellPosition Card::GetPosition() const
{
	return position;
}

void Card::SetCardCode(string ccode)
{
	///TOODO: Make any needed validations (if any)

	cardCode = ccode; 
}

string Card::GetCardCode()
{
	return cardCode;
}

int Card::GetCardID() const{
	return cardID;
}

void Card::SetCardID(int id) {
	cardID = id;
	if (id > nextID) {
		nextID = id;
	}
}


void Card::Draw(Output* pOutput, bool highlighted) const
{
	pOutput->DrawCell(position, cardCode, highlighted);
}


void Card::ReadCardInputs(Grid * pGrid)
{
	// we should not make it pure virtual because some Cards doesn't have parameters
	// and if we make it pure virtual, that will make those Cards abstract classes
}
void Card::Save(ofstream& OutFile)
{
	OutFile << cardID << " " << cardCode << " " << position.GetCellNum();
	SaveExtras(OutFile);
	OutFile << endl;
}
void Card::SaveExtras(ofstream& OutFile) 
{

}
void Card::Load(ifstream& Infile)
{
	int id;
	string code;
	int cellNum;

	Infile >> id >> code >> cellNum; 

	if (!Infile)
	{
		return;
	}

	SetCardID(id);
	cardCode = code;
	position = CellPosition(cellNum);
}


Card::~Card()
{
}

bool Card::IsValidPosition(const CellPosition& pos) const
{
	if (!pos.IsValidCell())
		return false;

	int cellNum = pos.GetCellNum();
	return cellNum != 1 && cellNum != NumVerticalCells * NumHorizontalCells;
}
