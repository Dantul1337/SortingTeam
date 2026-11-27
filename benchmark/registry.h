#pragma once

#include "sort_interface.h"
#include "forward_list_sort_interface.h"

#include <string>
#include <vector>

struct Algorithm
{
    std::string name;
    SortFunction sort;
    ForwardListSortFunction forwardListSort;
};

const std::vector<Algorithm> &algorithms();