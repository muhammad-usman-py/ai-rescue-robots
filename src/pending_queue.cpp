#include "pending_queue.h"
#include <stdexcept>
namespace rescue {
PendingQueue::~PendingQueue() {
    while (head_ != nullptr) {
        PendingNode* next = head_->next;
        delete head_;
        head_ = next;
    }
}
void PendingQueue::enqueue(int) {
    throw std::logic_error("Not implemented: pending queue enqueue");
}
bool PendingQueue::remove(int) {
    throw std::logic_error("Not implemented: pending queue removal");
}
} // namespace rescue
