#include "bubble_sort.h"

void BubbleSort::sort(Node *&head)
{
    if (head == nullptr)
        return;

    Node *sortedEnd = nullptr;
    bool swapped;

    do
    {
        swapped = false;
        Node *lastSwap = nullptr;

        for (Node *current = head;
             current->next != sortedEnd;
             current = current->next)
        {
            if (current->data > current->next->data)
            {
                const int value = current->data;
                current->data = current->next->data;
                current->next->data = value;

                lastSwap = current->next;
                swapped = true;
            }
        }

        if (swapped)
            sortedEnd = lastSwap;
    } while (swapped);
}