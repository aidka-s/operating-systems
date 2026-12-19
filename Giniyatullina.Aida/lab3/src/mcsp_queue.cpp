#include "mcsp_queue.hpp"

namespace lab3 {

struct McspQueue::Node {
    int value;
    Node* next;
    Node* allocatedNext;
};

McspQueue::McspQueue() {
    Node* dummy = new Node{0, nullptr, nullptr};
    head_ = dummy;
    tail_ = dummy;
    allocated_ = dummy;
}

McspQueue::~McspQueue() {
    Node* node = allocated_;
    while (node != nullptr) {
        Node* next = node->allocatedNext;
        delete node;
        node = next;
    }
}

void McspQueue::enqueue(int value) {
    Node* node = new Node{value, nullptr, allocated_};
    allocated_ = node;

    Node* tail = __atomic_load_n(&tail_, __ATOMIC_ACQUIRE);
    __atomic_store_n(&tail->next, node, __ATOMIC_RELEASE);
    __atomic_store_n(&tail_, node, __ATOMIC_RELEASE);
}

bool McspQueue::dequeue(int& value) {
    while (true) {
        Node* head = __atomic_load_n(&head_, __ATOMIC_ACQUIRE);
        Node* next = __atomic_load_n(&head->next, __ATOMIC_ACQUIRE);
        if (next == nullptr) {
            return false;
        }
        if (__atomic_compare_exchange_n(&head_, &head, next, false, __ATOMIC_ACQ_REL,
                                        __ATOMIC_ACQUIRE)) {
            value = next->value;
            return true;
        }
    }
}

bool McspQueue::empty() const {
    Node* head = __atomic_load_n(&head_, __ATOMIC_ACQUIRE);
    return __atomic_load_n(&head->next, __ATOMIC_ACQUIRE) == nullptr;
}

}  // namespace lab3