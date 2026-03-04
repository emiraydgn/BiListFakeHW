#ifndef BILIST_H
#define BILIST_H

#include <iostream>
#include <cstddef>

template<class T>
struct BiList {
    T val;
    BiList<T>* next;
    BiList<T>* prev;
};

template<class T>
BiList<T>* make_fake() {
    return new BiList<T>{ T(), nullptr, nullptr };
}

template<class T>
void clear(BiList<T>* fake) noexcept {
    BiList<T>* cur = fake->next;
    while (cur != nullptr) {
        BiList<T>* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    fake->next = nullptr;
    fake->prev = nullptr;
}

template<class T>
void destroy(BiList<T>* fake) noexcept {
    clear(fake);
    delete fake;
}

template<class T>
void push_front(BiList<T>* fake, const T& x) {
    BiList<T>* oldFirst = fake->next;
    BiList<T>* n = new BiList<T>{ x, oldFirst, nullptr };

    if (oldFirst != nullptr) {
        oldFirst->prev = n;
    } else {
        fake->prev = n;
    }
    fake->next = n;
}

template<class T>
void push_back(BiList<T>* fake, const T& x) {
    BiList<T>* oldLast = fake->prev;
    BiList<T>* n = new BiList<T>{ x, nullptr, oldLast };
    
    if (oldLast != nullptr) {
        oldLast->next = n;
    } else {
        fake->next = n;
    }
    fake->prev = n;
}

template<class T>
void pop_front(BiList<T>* fake) noexcept {
    if (fake->next == nullptr) return;
    
    BiList<T>* first = fake->next;
    BiList<T>* second = first->next;
    
    delete first;
    
    fake->next = second;
    if (second != nullptr) {
        second->prev = nullptr;
    } else {
        fake->prev = nullptr;
    }
}

template<class T>
void pop_back(BiList<T>* fake) noexcept {
    if (fake->prev == nullptr) return;
    
    BiList<T>* last = fake->prev;
    BiList<T>* before = last->prev;
    
    delete last;
    
    fake->prev = before;
    if (before != nullptr) {
        before->next = nullptr;
    } else {
        fake->next = nullptr;
    }
}

template<class T>
bool empty(const BiList<T>* fake) noexcept {
    return fake->next == nullptr;
}

template<class T>
void print_forward(const BiList<T>* fake) {
    for (BiList<T>* cur = fake->next; cur != nullptr; cur = cur->next) {
        std::cout << cur->val << ' ';
    }
    std::cout << "\n";
}

template<class T>
void print_backward(const BiList<T>* fake) {
    for (BiList<T>* cur = fake->prev; cur != nullptr; cur = cur->prev) {
        std::cout << cur->val << ' ';
    }
    std::cout << "\n";
}

template<class T>
void convert(BiList<T>* fake, const T* a, size_t n) {
    clear(fake);
    for (size_t i = 0; i < n; ++i) {
        push_back(fake, a[i]);
    }
}

#endif