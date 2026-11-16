#pragma once
namespace rescue {
struct PendingNode {
    int requestIndex = -1;
    PendingNode* next = nullptr;
};
// Five instances, one per urgency; stores indexes, does not own requests.
class PendingQueue {
public:
    PendingQueue() = default;
    ~PendingQueue();
    PendingQueue(const PendingQueue&) = delete;
    PendingQueue& operator=(const PendingQueue&) = delete;
    void enqueue(int requestIndex);
    bool remove(int requestIndex);
    const PendingNode* front() const { return head_; }
private:
    PendingNode* head_ = nullptr;
    PendingNode* tail_ = nullptr;
};
} // namespace rescue
