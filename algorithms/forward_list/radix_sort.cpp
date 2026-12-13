#include <forward_list>
#include <cstdint>
#include <iterator>

void radixSortForwardList(std::forward_list<int>& list)
{
    if (list.empty() || std::next(list.begin()) == list.end())
        return;

    for (int shift = 0; shift < 32; shift += 8)
    {
        std::forward_list<int> buckets[256];
        std::forward_list<int>::iterator tails[256];

        for (int bucket = 0; bucket < 256; bucket++)
        {
            tails[bucket] = buckets[bucket].before_begin();
        }

        while (!list.empty())
        {
            auto number = static_cast<std::uint32_t>(list.front());
            number = number ^ 0x80000000u;

            auto bucket = (number >> shift) & 255u;

            buckets[bucket].splice_after(
                tails[bucket], list, list.before_begin()
            );

            ++tails[bucket];
        }

        auto tail = list.before_begin();

        for (int bucket = 0; bucket < 256; bucket++)
        {
            if (buckets[bucket].empty())
                continue;

            list.splice_after(tail, buckets[bucket]);
            tail = tails[bucket];
        }
    }
}