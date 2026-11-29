#include "radix_sort.h"

#include <array>
#include <cstdint>

void RadixSort::sort(Node*& head)
{
    if (head == nullptr || head->next == nullptr)
        return;

    const auto keyOf = [](int value)
    {
        const auto key = static_cast<std::uint32_t>(value);
        return value < 0 ? std::uint32_t{0} - key : key;
    };

    Node beforeValues(0);
    beforeValues.next = head;
    Node beforeNegatives(0);
    Node* previous = &beforeValues;
    Node* negativeTail = &beforeNegatives;
    Node* current = head;

    while (current != nullptr)
    {
        Node* node = current;
        current = current->next;

        if (node->data < 0)
        {
            // убираем узел из исходного списка и добавляем в хвост отрицательных
            previous->next = current;
            node->next = nullptr;
            negativeTail->next = node;
            negativeTail = node;
        }
        else
        {
            previous = node;
        }
    }

    Node* negatives = beforeNegatives.next;
    head = beforeValues.next;

    for (int group = 0; group < 2; ++group)
    {
        // отрицательные идут от большего модуля к меньшему
        const bool descending = group == 0;
        Node*& list = descending ? negatives : head;

        std::uint32_t largest = 0;
        for (Node* node = list; node != nullptr; node = node->next)
        {
            const auto key = keyOf(node->data);
            if (key > largest)
                largest = key;
        }

        const int bitsPerPass = 8;
        // идём по байтам справа налево, пока у максимума ещё есть биты
        for (int shift = 0; shift < 32 && (largest >> shift) != 0; shift += bitsPerPass)
        {
            const int bucketCount = 256;
            Node beforeResult(0);
            std::array<Node*, bucketCount> tails{};

            while (list != nullptr)
            {
                Node* node = list;
                list = list->next;

                const int digit = (keyOf(node->data) >> shift) % bucketCount;
                const int index = descending ? bucketCount - 1 - digit : digit;
                Node* position = tails[index];

                // для новой корзины ищем ближайший хвост слева
                if (position == nullptr)
                {
                    position = &beforeResult;
                    for (int i = index - 1; i >= 0; --i)
                    {
                        if (tails[i] != nullptr)
                        {
                            position = tails[i];
                            break;
                        }
                    }
                }

                // вставляем узел после нужной позиции и запоминаем новый хвост
                node->next = position->next;
                position->next = node;
                tails[index] = node;
            }

            list = beforeResult.next;
        }
    }

    if (negatives != nullptr)
    {
        Node* tail = negatives;
        while (tail->next != nullptr)
            tail = tail->next;

        tail->next = head;
        head = negatives;
    }
}