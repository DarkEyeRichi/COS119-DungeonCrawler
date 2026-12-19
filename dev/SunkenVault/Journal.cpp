#include "Journal.h"

#include "SaveFormat.h"

#include <iostream>
#include <string>

// The text of every page. PAGE_TEXT[0] is page 1.
// Adding a line here adds a page to the journal.
const std::vector<std::string> PAGE_TEXT =
{
    "Day 2. The Warden doubled the watch on the Tide Gate again. He says the\n"
    "  Crown belongs to the vault and to no one who walks in the sun.",

    "Day 6. We caught smugglers digging in from the river side. They laughed\n"
    "  at us. They did not know what a river does to a tunnel once it finds one.",

    "Day 7. Water on the lower stair by morning. The guards at the pit held\n"
    "  their posts until it reached their chests. None of them came back up.",

    "Day 8. The Warden would not leave the Crown. He opened the Tide Gate\n"
    "  himself and walked down into the dark. If you are reading this, he is\n"
    "  still there."
};

Journal::Journal()
    : m_found(PAGE_TEXT.size(), false)
{
}

void Journal::addPage(int pageNumber)
{
    if (pageNumber >= 1 && pageNumber <= getTotalPages())
    {
        m_found[pageNumber - 1] = true;
    }
}

bool Journal::hasPage(int pageNumber) const
{
    if (pageNumber < 1 || pageNumber > getTotalPages())
    {
        return false;
    }

    return m_found[pageNumber - 1];
}

int Journal::getPagesFound() const
{
    int count = 0;

    for (bool found : m_found)
    {
        if (found)
        {
            ++count;
        }
    }

    return count;
}

int Journal::getTotalPages() const
{
    return static_cast<int>(m_found.size());
}

void Journal::print() const
{
    std::cout << "\n--- Journal (" << getPagesFound() << " of " << getTotalPages() << " pages found) ---\n";

    if (getPagesFound() == 0)
    {
        std::cout << "You have not found any pages yet. They are lying around the vault.\n";
        return;
    }

    for (int page = 1; page <= getTotalPages(); ++page)
    {
        std::cout << "Page " << page << "\n";

        if (hasPage(page))
        {
            std::cout << "  " << PAGE_TEXT[page - 1] << "\n";
        }
        else
        {
            std::cout << "  (not found yet)\n";
        }
    }

    if (getPagesFound() == getTotalPages())
    {
        std::cout << "The journal is complete.\n";
    }
}

void Journal::save(std::ostream& out) const
{
    for (bool found : m_found)
    {
        SaveFormat::writeFlag(out, "page", found);
    }
}

bool Journal::load(std::istream& in)
{
    // The journal always has the same number of pages, so the file has to
    // have one line for each of them.
    for (std::size_t i = 0; i < m_found.size(); ++i)
    {
        bool found = false;

        if (!SaveFormat::readFlag(in, "page", found))
        {
            return false;
        }

        m_found[i] = found;
    }

    return true;
}
