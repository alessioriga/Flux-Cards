// flux_cards_start.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include "Card.h"
#include "Deck.h"
#include <iostream>
#include <cstdlib> // Needed for rand() and srand()
#include <ctime>   // Needed for time()
#include <vector> //need for vectors
#include <algorithm> //needed for the random shuffle
#include <random>


using namespace std;

bool get_charge(int counter);
string get_suit();
char get_value();
void play_game(const Deck& deck);
int get_card_value(char card_value);
/**
 * @brief Displays all cards in the deck.
 *
 * @param deck The deck to display.
 */
void displayDeck(const Deck& deck);

int main()
{
	Deck myDeck;
	cout << "Total cards: " << myDeck.getCardCount() << endl;
	cout << "Before Shuffle:" << endl;
	displayDeck(myDeck);

	// Shuffle the deck.
	myDeck.shuffle();

	cout << "After Shuffle:" << endl;
	displayDeck(myDeck);

	// Play a round using the new deck.
	play_game(myDeck);

	// Check the deck for duplicate cards.
	bool hasDuplicates = false;

	for (size_t i = 0; i < myDeck.getCardCount(); i++)
	{
		const Card* card1 = myDeck.getCard(i);

		for (size_t j = i + 1; j < myDeck.getCardCount(); j++)
		{
			const Card* card2 = myDeck.getCard(j);

			if (card1->getValue() == card2->getValue() &&
				card1->getSuit() == card2->getSuit() &&
				card1->getCharge() == card2->getCharge())
			{
				hasDuplicates = true;
			}
		}
	}

	if (hasDuplicates)
	{
		cout << "Duplicate cards found!" << endl;
	}
	else
	{
		cout << "All cards are unique!" << endl;
	}
	
}

void play_game(const Deck& deck) 
{
	const Card* computer_card = deck.getCard(0);
	const Card* human_card = deck.getCard(1);

	int computer_value = get_card_value(computer_card->getValue());
	int human_value = get_card_value(human_card->getValue());

	if (computer_value > human_value) {
		cout << "Computer wins!" << endl;
	}
	else if (human_value > computer_value) {
		cout << "Human wins!" << endl;
	}
	else {
		cout << "A draw!" << endl;
	}
}

int get_card_value(char the_card_value) {
	int int_value;
	switch (the_card_value) {
	case 'A':
		int_value = 1 ;
		break;
	case 'B':
		int_value = 2;
		break;
	case 'C':
		int_value = 3;
		break;
	case 'D':
		int_value = 4;
		break;
	case 'E':
		int_value = 5;
		break;
	}
	return int_value;
}

//return the value for each card
char get_value() {
	char values[5] = { 'A', 'B', 'C', 'D', 'E'};
	int randomNum = rand() % 5;
	return values[randomNum];
}

//return the suit for each card
string get_suit() {
	string suits[5] = { "Mercury", "Venus", "Mars", "Jupiter", "Saturn"};
	// Generate a random number between 0 and 4
	int randomNum = rand() % 5;
	return suits[randomNum];
}

//get the charge for each card
bool get_charge(int counter) {
	bool theCharge;

	if (counter % 2 == 0) {
		theCharge = true;
	}
	else {
		theCharge = false;
	}
	return theCharge;
}

void displayDeck(const Deck& deck)
{
	for (size_t i = 0; i < deck.getCardCount(); i++)
	{
		const Card* currentCard = deck.getCard(i);

		if (currentCard != nullptr)
		{
			cout << currentCard->getValue()
				<< " of " << currentCard->getSuit()
				<< " with a "
				<< (currentCard->getCharge() ? "Positive" : "Negative")
				<< " charge" << endl;
		}
	}
}
