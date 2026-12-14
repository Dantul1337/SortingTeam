#include <forward_list>
#include <cstdint>
#include <iterator>

void radixSortForwardList(std::forward_list<int>& list)
{
    // если список пустой или содержит один элемент
    if (list.empty() || std::next(list.begin()) == list.end())
        return;

    for (int shift = 0; shift < 32; shift += 8)
    {
        std::forward_list<int> buckets[256];
        std::forward_list<int>::iterator tails[256];

        // устанавливаем хвосты перед началом каждой корзины
        for (int bucket = 0; bucket < 256; bucket++)
        {
            tails[bucket] = buckets[bucket].before_begin();
        }

        // распределяем элементы по корзинам
        while (!list.empty())
        {
            // приводим число к беззнаковому типу
            auto number = static_cast<std::uint32_t>(list.front());

            // инвертируем знаковый бит для сортировки отрицательных
            number = number ^ 0x80000000u;

            // выделяем нужные 8 бит и получаем номер корзины
            auto bucket = (number >> shift) & 255u;

            // переносим первый узел списка в конец корзины
            buckets[bucket].splice_after(
                tails[bucket], list, list.before_begin()
            );

            // обновляем хвост корзины
            ++tails[bucket];
        }

        // хвост собираемого списка
        auto tail = list.before_begin();

        // соединяем корзины по возрастанию их номеров
        for (int bucket = 0; bucket < 256; bucket++)
        {
            // пропускаем пустые корзины
            if (buckets[bucket].empty())
                continue;

            // присоединяем всю корзину без копирования узлов
            list.splice_after(tail, buckets[bucket]);

            // обновляем хвост списка
            tail = tails[bucket];
        }
    }
}