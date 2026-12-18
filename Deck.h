
#pragma once

#include <cstddef>
#include <vector>

#include "Card.h"

/**
 * @brief Represents and manages the Flux Deck card deck.
 *
 * The deck contains 50 unique cards, each defined by
 * a value, a planetary suit and a charge.
 */
class Deck {
private:
    // Stores pointers to the Card objects in the deck.
    std::vector<Card*> cards;

public:
    /**
     * @brief Constructs a new deck of cards.
     */
    Deck();

    /**
     * @brief Destroys the deck and releases allocated memory.
     */
    ~Deck();

    /**
     * @brief Prevents the deck from being copied.
     *
     * @details Avoids multiple Deck objects owning the same
     * dynamically allocated cards, preventing double deletion.
     */
    Deck(const Deck&) = delete;

    /**
     * @brief Prevents copy assignment between decks.
     *
     * @details Ensures that a deck cannot share ownership
     * of dynamically allocated cards with another deck.
     */
    Deck& operator=(const Deck&) = delete;

    /**
     * @brief Returns the number of cards currently in the deck.
     *
     * @return The total number of cards in the deck.
     */
    std::size_t getCardCount() const;

    /**
     * @brief Returns a pointer to a card at the specified index.
     *
     * @param index The position of the card in the deck.
     * @return A pointer to the requested card, or nullptr if the index is invalid.
     */
    const Card* getCard(std::size_t index) const;

    /**
     * @brief Shuffles the cards in the deck into a random order.
     */
    void shuffle();
};
