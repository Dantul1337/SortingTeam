#include "radix_sort.h"

#include <cstdint>

void RadixSort::sort(Node*& head) {

    if (head == nullptr || head->next == nullptr) {
        return;
    }

    for (int shift = 0; shift < 32; shift += 8) {
        Node* heads[256] = {};
        Node* tails[256] = {};

        Node* current = head;

        while (current != nullptr) {

            auto number = static_cast<std::uint32_t>(current->data);
            number = number ^ 0x80000000u;

            auto bucket = (number >> shift) & 255u;

            Node* next = current->next;
            current->next = nullptr;

            if (heads[bucket] == nullptr){
                heads[bucket] = current;
                tails[bucket] = current;
            }
            else {
                tails[bucket]->next = current;
                tails[bucket] = current;
            }
            current = next;
        }

        head = nullptr;
        Node* tail = nullptr;

        for (int bucket = 0; bucket < 256; bucket++){

            if (heads[bucket] == nullptr){
                continue;
            }

            if (head == nullptr){
                head = heads[bucket];
                tail = tails[bucket];
            }

            else {
                tail->next = heads[bucket];
                tail = tails[bucket];
            }
        }
    }
}