#include "Trader.h"

#include "SaveFormat.h"

// The highest price a save file may give an offer.
const int MAX_SAVED_PRICE = 10000;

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

void Trader::save(std::ostream& out) const
{
    // writeItems wants a list of items, so the items are copied out of the
    // offers first.
    std::vector<Item> goods;

    for (const TradeOffer& offer : m_offers)
    {
        goods.push_back(offer.item);
    }

    SaveFormat::writeItems(out, "offers", goods);

    for (const TradeOffer& offer : m_offers)
    {
        SaveFormat::writeNumber(out, "price", offer.price);
    }
}

bool Trader::load(std::istream& in)
{
    std::vector<Item> goods;

    if (!SaveFormat::readItems(in, "offers", goods))
    {
        return false;
    }

    // The saved stock replaces the stock the dungeon was built with.
    m_offers.clear();

    // The prices come in the same order as the items.
    for (const Item& item : goods)
    {
        int price = 0;

        if (!SaveFormat::readNumber(in, "price", 0, MAX_SAVED_PRICE, price))
        {
            return false;
        }

        addOffer(item, price);
    }

    return true;
}
