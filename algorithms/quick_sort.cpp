#include "quick_sort.h"

struct Chain
{
    Node* head = nullptr;
    Node* tail = nullptr;

    void append(Node* node)
    {
        node->next = nullptr;

        if (tail)
            tail->next = node;
        else
            head = node;

        tail = node;
    }

    void appendChain(Chain& other)
    {
        if (!other.head)
            return;

        if (tail)
            tail->next = other.head;
        else
            head = other.head;

        tail = other.tail;

        other.head = nullptr;
        other.tail = nullptr;
    }
};

static Chain quickSortChain(Node* head)
{
    if (!head || !head->next)
        return {head, head};

    Node* middle = head;
    Node* fast = head;

    while (fast && fast->next)
    {
        middle = middle->next;
        fast = fast->next->next;
    }

    const int pivot = middle->data;

    Chain less, equal, greater;

    for (Node* node = head; node != nullptr;)
    {
        Node* next = node->next;

        if (node->data < pivot)
            less.append(node);
        else if (node->data > pivot)
            greater.append(node);
        else
            equal.append(node);

        node = next;
    }

    Chain result = quickSortChain(less.head);
    Chain sortedGreater = quickSortChain(greater.head);

    result.appendChain(equal);
    result.appendChain(sortedGreater);

    return result;
}

void QuickSort::sort(Node*& head)
{
    Chain result = quickSortChain(head);
    head = result.head;
}