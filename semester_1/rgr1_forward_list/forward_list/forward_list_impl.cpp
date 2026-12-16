#include "forward_list_impl.h"

ForwardList::Iterator ForwardList::begin() {
    return Iterator(head->next);
}

ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}

ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(head->next);
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
    return ConstIterator(head->next);
}

ForwardList::ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}

ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(head);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(head);
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(head);
}

ForwardList::ForwardList() {
    head = new Node(0);
    size = 0;
}

ForwardList::ForwardList(const ForwardList& other) {
    head = new Node(0);
    size = 0;
    Node* tail = head;
    Node* cur = other.head->next;
    while (cur != nullptr) {
        tail->next = new Node(cur->value);
        tail = tail->next;
        cur = cur->next;
        size++;
    }
}

ForwardList::ForwardList(size_t count, int32_t value) {
    head = new Node(0);
    size = 0;
    for (size_t i = 0; i < count; i++) {
        PushFront(value);
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> list) {
    head = new Node(0);
    size = 0;
    Node* tail = head;
    for (int32_t x : list) {
        tail->next = new Node(x);
        tail = tail->next;
        size++;
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this == &other) {
        return *this;
    }
    Clear();
    Node* tail = head;
    Node* cur = other.head->next;
    while (cur != nullptr) {
        tail->next = new Node(cur->value);
        tail = tail->next;
        cur = cur->next;
        size++;
    }
    return *this;
}

ForwardList::~ForwardList() {
    Clear();
    delete head;
}

void ForwardList::PushFront(int32_t value) {
    Node* node = new Node(value);
    node->next = head->next;
    head->next = node;
    size++;
}

void ForwardList::PopFront() {
    if (head->next == nullptr) {
        return;
    }
    Node* first = head->next;
    head->next = first->next;
    delete first;
    size--;
}

void ForwardList::Remove(int32_t value) {
    Node* prev = head;
    while (prev->next != nullptr) {
        if (prev->next->value == value) {
            Node* to_delete = prev->next;
            prev->next = to_delete->next;
            delete to_delete;
            size--;
        } else {
            prev = prev->next;
        }
    }
}

void ForwardList::Clear() {
    while (head->next != nullptr) {
        PopFront();
    }
}

bool ForwardList::FindByValue(int32_t value) {
    Node* cur = head->next;
    while (cur != nullptr) {
        if (cur->value == value) {
            return true;
        }
        cur = cur->next;
    }
    return false;
}

void ForwardList::Print(std::ostream& out) {
    Node* cur = head->next;
    while (cur != nullptr) {
        out << cur->value;
        if (cur->next != nullptr) {
            out << ' ';
        }
        cur = cur->next;
    }
}

int32_t ForwardList::Front() const {
    return head->next->value;
}

size_t ForwardList::Size() const {
    return size;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (this == &other) {
        return;
    }
    SpliceAfter(pos, other, other.cbefore_begin(), other.cend());
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    if (pos.position == nullptr || it.position == nullptr || it.position->next == nullptr) {
        return;
    }
    if (pos.position == it.position || pos.position == it.position->next) {
        return;
    }
    Node* node = it.position->next;
    it.position->next = node->next;
    node->next = pos.position->next;
    pos.position->next = node;
    if (this != &other) {
        size++;
        other.size--;
    }
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator first,
                              ConstIterator last) {
    if (pos.position == nullptr || first.position == nullptr) {
        return;
    }
    if (first.position == last.position || first.position->next == last.position) {
        return;
    }
    if (pos.position == first.position) {
        return;
    }
    Node* first_moved = first.position->next;
    Node* tail = first_moved;
    size_t count = 1;
    while (tail->next != last.position && tail->next != nullptr) {
        tail = tail->next;
        count++;
    }
    if (pos.position == tail) {
        return;
    }
    first.position->next = last.position;
    tail->next = pos.position->next;
    pos.position->next = first_moved;
    if (this != &other) {
        size += count;
        other.size -= count;
    }
}
