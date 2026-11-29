#include "forward_list_sort_interface.h"

#include <array>
#include <cstdint>

void radixSortForwardList(std::forward_list<int>& values)
{
    if (values.empty())
        return;

    const auto keyOf = [](int value)
    {
        const int key = value < 0 ? -value : value;
        return static_cast<std::uint32_t>(key);
    };

    using List = std::forward_list<int>;
    List negatives;
    auto negativeTail = negatives.before_begin();
    auto previous = values.before_begin();
    auto current = values.begin();

    while (current != values.end())
    {
        const auto node = current;
        ++current;

        if (*node < 0)
        {
            negatives.splice_after(negativeTail, values, previous);
            negativeTail = node;
            // после переноса следующий узел теперь стоит сразу за previous
        }
        else
        {
            previous = node;
        }
    }

    for (int group = 0; group < 2; ++group)
    {
        const bool descending = group == 0;
        List& list = descending ? negatives : values;

        // по самому большому модулю определяем, сколько проходов нужно
        std::uint32_t largest = 0;
        for (int value : list)
        {
            const auto key = keyOf(value);
            if (key > largest)
                largest = key;
        }

        const int bitsPerPass = 8;
        const auto beforeFirst = list.before_begin();
        // идем по байтам справа налево, пока у максимума еще есть биты
        for (int shift = 0; shift < 32 && (largest >> shift) != 0; shift += bitsPerPass)
        {
            const int bucketCount = 256;
            std::array<List, bucketCount> buckets;
            std::array<List::iterator, bucketCount> tails;

            // у пустой корзины вставляем после позиции перед первым узлом
            for (int i = 0; i < bucketCount; ++i)
                tails[i] = buckets[i].before_begin();

            while (!list.empty())
            {
                const auto node = list.begin();
                // сдвиг убирает прошлые байты, остаток дает номер корзины
                const auto index = (keyOf(*node) >> shift) % bucketCount;

                // кладем в хвост
                buckets[index].splice_after(tails[index], list, beforeFirst);
                tails[index] = node;
            }

            for (int i = 0; i < bucketCount; ++i)
            {
                const int index = descending ? i : bucketCount - 1 - i;
                list.splice_after(beforeFirst, buckets[index]);
            }
        }
    }

    // ставим отсортированные отрицательные перед неотрицательными
    values.splice_after(values.before_begin(), negatives);
}