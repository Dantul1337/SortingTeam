#include "forward_list_sort_interface.h"

#include <iterator>
#include <utility>

static std::forward_list<int> quickSortRecursive(
    std::forward_list<int> values)
{
    const auto size = std::distance(values.begin(), values.end());

    if (size < 2)
        return values;

    auto middle = values.begin();
    std::advance(middle, size / 2);

    const int pivot = *middle;

    std::forward_list<int> less;
    std::forward_list<int> equal;
    std::forward_list<int> greater;

    auto lessTail = less.before_begin();
    auto equalTail = equal.before_begin();
    auto greaterTail = greater.before_begin();

    while (!values.empty())
    {
        auto current = values.begin();

        if (*current < pivot)
        {
            less.splice_after(lessTail, values, values.before_begin());
            lessTail = current;
        }
        else if (*current > pivot)
        {
            greater.splice_after(greaterTail, values, values.before_begin());
            greaterTail = current;
        }
        else
        {
            equal.splice_after(equalTail, values, values.before_begin());
            equalTail = current;
        }
    }

    less = quickSortRecursive(std::move(less));
    greater = quickSortRecursive(std::move(greater));

    auto lessEnd = less.before_begin();

    for (auto it = less.begin(); it != less.end(); ++it)
        lessEnd = it;

    less.splice_after(lessEnd, equal);
    less.splice_after(equalTail, greater);

    return less;
}

void quickSortForwardList(std::forward_list<int>& values)
{
    values = quickSortRecursive(std::move(values));
}