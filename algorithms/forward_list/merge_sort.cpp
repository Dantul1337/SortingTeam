#include "forward_list_sort_interface.h"

#include <cstddef>
#include <iterator>

namespace
{

void mergeSort(std::forward_list<int>& values)
{
    const std::size_t size = static_cast<std::size_t>(
        std::distance(values.begin(), values.end()));

    if (size < 2)
        return;

    const std::size_t leftSize = size / 2;

    std::forward_list<int> right;
    auto beforeRight = values.before_begin();

    for (std::size_t i = 0; i < leftSize; ++i)
        ++beforeRight;

    right.splice_after(right.before_begin(), values, beforeRight, values.end());

    mergeSort(values);
    mergeSort(right);

    std::forward_list<int> merged;
    auto mergedTail = merged.before_begin();

    while (!values.empty() && !right.empty())
    {
        if (values.front() <= right.front())
            merged.splice_after(mergedTail, values, values.before_begin());
        else
            merged.splice_after(mergedTail, right, right.before_begin());

        ++mergedTail;
    }

    if (!values.empty())
        merged.splice_after(mergedTail, values, values.before_begin(), values.end());

    if (!right.empty())
        merged.splice_after(mergedTail, right, right.before_begin(), right.end());

    values.swap(merged);
}

} // namespace

void mergeSortForwardList(std::forward_list<int>& values)
{
    mergeSort(values);
}
