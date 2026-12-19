#pragma once

namespace lab3 {

class McspQueue {
 public:
    McspQueue();
    ~McspQueue();

    McspQueue(const McspQueue&) = delete;
    McspQueue& operator=(const McspQueue&) = delete;

    void enqueue(int value);
    bool dequeue(int& value);
    bool empty() const;

 private:
    struct Node;

    alignas(64) Node* head_ = nullptr;
    alignas(64) Node* tail_ = nullptr;
    Node* allocated_ = nullptr;
};

}  // namespace lab3