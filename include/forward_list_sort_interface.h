#pragma once

#include <forward_list>

using ForwardListSortFunction =
    void (*)(std::forward_list<int> &);

void bubbleSortForwardList(std::forward_list<int> &values);
void insertionSortForwardList(std::forward_list<int> &values);
void mergeSortForwardList(std::forward_list<int> &values);
void quickSortForwardList(std::forward_list<int> &values);
void radixSortForwardList(std::forward_list<int> &values);