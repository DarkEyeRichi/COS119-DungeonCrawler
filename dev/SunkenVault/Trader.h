#pragma once

#include "Item.h"

#include <cstddef>
#include <vector>

// One thing for sale: the item, and the least a treasure has to be worth
// to pay for it.
struct TradeOffer
{
    Item item;
    int price;
};

// The smuggler's ghost. It swaps the goods it is guarding for treasure the
// player is carrying. It only keeps the list of what is for sale. The Game
// class runs the conversation with the player.
class Trader
{
public:
    void addOffer(const Item& item, int price);

    bool hasOffers() const;
    const std::vector<TradeOffer>& getOffers() const;

    // Takes the offer at this position out of the stock and returns the item.
    // The position must be one that exists (0 is the first offer).
    Item sell(std::size_t index);

private:
    std::vector<TradeOffer> m_offers;
};
