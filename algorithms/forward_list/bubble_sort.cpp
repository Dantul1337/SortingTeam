#include "forward_list_sort_interface.h"

#include <iterator>

void bubbleSortForwardList(std::forward_list<int> &values)
{
    if (values.empty())
        return;

    auto sortedEnd = values.end();
    bool swapped;

    do
    {
        swapped = false;

        auto lastSwap = values.end();
        auto current = values.begin();
        auto next = std::next(current);

        while (next != sortedEnd)
        {
            if (*current > *next)
            {
                const int value = *current;
                *current = *next;
                *next = value;

                lastSwap = next;
                swapped = true;
            }

            current = next;
            ++next;
        }

        if (swapped)
            sortedEnd = lastSwap;
    } while (swapped);
}