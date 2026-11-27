#include "registry.h"

#include "algorithms/bubble_sort.h"
#include "algorithms/insertion_sort.h"
#include "algorithms/merge_sort.h"
#include "algorithms/quick_sort.h"
#include "algorithms/radix_sort.h"

const std::vector<Algorithm> &algorithms()
{
    static const std::vector<Algorithm> list = {
        {"BubbleSort", &BubbleSort::sort, &bubbleSortForwardList},

#ifdef HAS_FORWARD_LIST_INSERTION_SORT
        {"InsertionSort", &InsertionSort::sort, &insertionSortForwardList},
#else
        {"InsertionSort", &InsertionSort::sort, nullptr},
#endif

#ifdef HAS_FORWARD_LIST_MERGE_SORT
        {"MergeSort", &MergeSort::sort, &mergeSortForwardList},
#else
        {"MergeSort", &MergeSort::sort, nullptr},
#endif

#ifdef HAS_FORWARD_LIST_QUICK_SORT
        {"QuickSort", &QuickSort::sort, &quickSortForwardList},
#else
        {"QuickSort", &QuickSort::sort, nullptr},
#endif

#ifdef HAS_FORWARD_LIST_RADIX_SORT
        {"RadixSort", &RadixSort::sort, &radixSortForwardList},
#else
        {"RadixSort", &RadixSort::sort, nullptr},
#endif
    };

    return list;
}