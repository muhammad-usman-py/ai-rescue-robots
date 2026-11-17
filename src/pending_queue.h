#pragma once
namespace rescue {
struct PendingNode { int requestIndex; PendingNode* next; };
class PendingQueue {
    PendingNode* head_=nullptr;
    PendingNode* tail_=nullptr;
public:
    PendingQueue()=default;
    ~PendingQueue();
    PendingQueue(const PendingQueue&)=delete;
    PendingQueue& operator=(const PendingQueue&)=delete;
    void enqueue(int requestIndex);
    bool remove(int requestIndex);
    bool contains(int requestIndex) const;
    const PendingNode* front() const { return head_; }
};
}
