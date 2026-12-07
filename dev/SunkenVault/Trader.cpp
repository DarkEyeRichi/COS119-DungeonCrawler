#include "Trader.h"

void Trader::addOffer(const Item& item, int price)
{
    m_offers.push_back(TradeOffer{ item, price });
}

bool Trader::hasOffers() const
{
    return !m_offers.empty();
}

const std::vector<TradeOffer>& Trader::getOffers() const
{
    return m_offers;
}

Item Trader::sell(std::size_t index)
{
    // Copy the item first. Erasing the offer removes the original.
    Item sold = m_offers[index].item;
    m_offers.erase(m_offers.begin() + index);
    return sold;
}
