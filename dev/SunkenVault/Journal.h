#pragma once

#include <vector>

// The torn pages of an old journal that the player finds while exploring.
// Read together they tell the story of how the vault flooded.
class Journal
{
public:
    Journal();

    // Records that a page was found. Page numbers start at 1.
    // A number that is not a real page is ignored.
    void addPage(int pageNumber);

    bool hasPage(int pageNumber) const;
    int getPagesFound() const;
    int getTotalPages() const;

    // Prints every page found so far, in page order.
    void print() const;

private:
    // One true or false for each page. m_found[0] is page 1.
    std::vector<bool> m_found;
};
