#include "FluxGame.h"

#include <iostream>

using namespace std;

FluxGame::FluxGame()
{
	// Shuffle the deck when a game is created.
	this->deck.shuffle();
}

void FluxGame::play()
{
	cout << "Starting Flux Deck..." << endl;

	// Get the first two cards from the shuffled deck.
	const Card* computerCard = this->deck.getCard(0);
	const Card* humanCard = this->deck.getCard(1);

	// Display the cards selected for the round.
	cout << "Computer: " << computerCard->getValue()
		<< " of " << computerCard->getSuit() << endl;

	cout << "Human: " << humanCard->getValue()
		<< " of " << humanCard->getSuit() << endl;

	// Convert the card letters into numerical value.
	int computerValue = this->getCardValue(computerCard->getValue());
	int humanValue = this->getCardValue(humanCard->getValue());

	// Display the numerical values for testing.
	cout << "Computer value: " << computerValue << endl;
	cout << "Human Value: " << humanValue << endl;

	// Compare the numerical values of both cards.
	if (computerValue > humanValue)
	{
		cout << "Computer wins!" << endl;
	}
	else if (humanValue > computerValue)
	{
		cout << "Human wins!" << endl;
	}
	else
	{
		cout << "Draw!" << endl;
	}
}

int FluxGame::getCardValue(char value) const
{
	switch (value)
	{
	case 'A':
		return 1;
	case 'B':
		return 2;
	case 'C':
		return 3;
	case 'D':
		return 4;
	case 'E':
		return 5;
	default:
		return 0;
	}
}