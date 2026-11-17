#include "pending_queue.h"
#include <stdexcept>
namespace rescue {
PendingQueue::~PendingQueue() {
    while(head_) { PendingNode* next=head_->next; delete head_; head_=next; }
}
bool PendingQueue::contains(int index) const {
    for(const PendingNode* n=head_;n;n=n->next) if(n->requestIndex==index) return true;
    return false;
}
void PendingQueue::enqueue(int index) {
    // Callers enforce single membership; invariant checks verify it each tick.
    if(index<0) throw std::invalid_argument("Negative request index");
    PendingNode* n=new PendingNode{index,nullptr};
    if(tail_) tail_->next=n; else head_=n;
    tail_=n;
}
bool PendingQueue::remove(int index) {
    PendingNode* previous=nullptr;
    for(PendingNode* n=head_;n;previous=n,n=n->next) {
        if(n->requestIndex!=index) continue;
        if(previous) previous->next=n->next; else head_=n->next;
        if(tail_==n) tail_=previous;
        delete n; return true;
    }
    return false;
}
}
