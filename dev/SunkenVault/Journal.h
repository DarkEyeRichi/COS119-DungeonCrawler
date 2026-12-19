#pragma once

#include <istream>
#include <ostream>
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

    // Writes one line to the save file for each page: 1 for found, 0 for not.
    void save(std::ostream& out) const;

    // Reads back what save wrote. Returns false when the file is damaged.
    bool load(std::istream& in);

private:
    // One true or false for each page. m_found[0] is page 1.
    std::vector<bool> m_found;
};
