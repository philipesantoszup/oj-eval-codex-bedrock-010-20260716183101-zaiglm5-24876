#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>

namespace sjtu {
/**
 * a data container like std::list
 * allocate random memory addresses for data and they are doubly-linked in a list.
 */
template<typename T>
class list {
protected:
    class node {
    public:
        T *data;
        node *prev;
        node *next;

        node() : data(nullptr), prev(nullptr), next(nullptr) {}

        node(const T &val, node *p = nullptr, node *n = nullptr) : prev(p), next(n) {
            data = new T(val);
        }

        ~node() {
            if (data) {
                delete data;
                data = nullptr;
            }
        }
    };

    node *head;  // sentinel head (dummy node before first element)
    node *tail;  // sentinel tail (dummy node after last element)
    size_t _size;

    /**
     * insert node cur before node pos
     * return the inserted node cur
     */
    node *insert(node *pos, node *cur) {
        cur->prev = pos->prev;
        cur->next = pos;
        pos->prev->next = cur;
        pos->prev = cur;
        ++_size;
        return cur;
    }

    /**
     * remove node pos from list (no need to delete the node)
     * return the removed node pos
     */
    node *erase(node *pos) {
        pos->prev->next = pos->next;
        pos->next->prev = pos->prev;
        --_size;
        return pos;
    }

public:
    class const_iterator;
    class iterator {
    private:
        node *ptr;
        const list *container;

    public:
        iterator(node *p = nullptr, const list *c = nullptr) : ptr(p), container(c) {}

        /**
         * iter++
         */
        iterator operator++(int) {
            if (ptr == nullptr || container == nullptr || ptr == container->tail)
                throw invalid_iterator();
            iterator tmp = *this;
            ptr = ptr->next;
            return tmp;
        }

        /**
         * ++iter
         */
        iterator & operator++() {
            if (ptr == nullptr || container == nullptr || ptr == container->tail)
                throw invalid_iterator();
            ptr = ptr->next;
            return *this;
        }

        /**
         * iter--
         */
        iterator operator--(int) {
            if (ptr == nullptr || container == nullptr || ptr == container->head->next)
                throw invalid_iterator();
            iterator tmp = *this;
            ptr = ptr->prev;
            return tmp;
        }

        /**
         * --iter
         */
        iterator & operator--() {
            if (ptr == nullptr || container == nullptr || ptr == container->head->next)
                throw invalid_iterator();
            ptr = ptr->prev;
            return *this;
        }

        /**
         * TODO *it
         * remember to throw if iterator is invalid
         */
        T & operator *() const {
            if (ptr == nullptr || container == nullptr || ptr == container->head || ptr == container->tail)
                throw invalid_iterator();
            return *(ptr->data);
        }

        /**
         * TODO it->field
         * remember to throw if iterator is invalid
         */
        T * operator ->() const {
            if (ptr == nullptr || container == nullptr || ptr == container->head || ptr == container->tail)
                throw invalid_iterator();
            return ptr->data;
        }

        /**
         * a operator to check whether two iterators are same (pointing to the same memory).
         */
        bool operator==(const iterator &rhs) const {
            return ptr == rhs.ptr;
        }

        bool operator==(const const_iterator &rhs) const {
            return ptr == rhs.ptr;
        }

        /**
         * some other operator for iterator.
         */
        bool operator!=(const iterator &rhs) const {
            return ptr != rhs.ptr;
        }

        bool operator!=(const const_iterator &rhs) const {
            return ptr != rhs.ptr;
        }

        friend class const_iterator;
        friend class list;
    };

    /**
     * TODO
     * has same function as iterator, just for a const object.
     * should be able to construct from an iterator.
     */
    class const_iterator {
    private:
        const node *ptr;
        const list *container;

    public:
        const_iterator(const node *p = nullptr, const list *c = nullptr) : ptr(p), container(c) {}

        const_iterator(const iterator &it) : ptr(it.ptr), container(it.container) {}

        /**
         * iter++
         */
        const_iterator operator++(int) {
            if (ptr == nullptr || container == nullptr || ptr == container->tail)
                throw invalid_iterator();
            const_iterator tmp = *this;
            ptr = ptr->next;
            return tmp;
        }

        /**
         * ++iter
         */
        const_iterator & operator++() {
            if (ptr == nullptr || container == nullptr || ptr == container->tail)
                throw invalid_iterator();
            ptr = ptr->next;
            return *this;
        }

        /**
         * iter--
         */
        const_iterator operator--(int) {
            if (ptr == nullptr || container == nullptr || ptr == container->head->next)
                throw invalid_iterator();
            const_iterator tmp = *this;
            ptr = ptr->prev;
            return tmp;
        }

        /**
         * --iter
         */
        const_iterator & operator--() {
            if (ptr == nullptr || container == nullptr || ptr == container->head->next)
                throw invalid_iterator();
            ptr = ptr->prev;
            return *this;
        }

        /**
         * TODO *it
         * remember to throw if iterator is invalid
         */
        const T & operator *() const {
            if (ptr == nullptr || container == nullptr || ptr == container->head || ptr == container->tail)
                throw invalid_iterator();
            return *(ptr->data);
        }

        /**
         * TODO it->field
         * remember to throw if iterator is invalid
         */
        const T * operator ->() const {
            if (ptr == nullptr || container == nullptr || ptr == container->head || ptr == container->tail)
                throw invalid_iterator();
            return ptr->data;
        }

        /**
         * a operator to check whether two iterators are same (pointing to the same memory).
         */
        bool operator==(const iterator &rhs) const {
            return ptr == rhs.ptr;
        }

        bool operator==(const const_iterator &rhs) const {
            return ptr == rhs.ptr;
        }

        /**
         * some other operator for iterator.
         */
        bool operator!=(const iterator &rhs) const {
            return ptr != rhs.ptr;
        }

        bool operator!=(const const_iterator &rhs) const {
            return ptr != rhs.ptr;
        }

        friend class iterator;
        friend class list;
    };

    /**
     * TODO Constructs
     * Atleast two: default constructor, copy constructor
     */
    list() : _size(0) {
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;
    }

    list(const list &other) : _size(0) {
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;

        for (node *p = other.head->next; p != other.tail; p = p->next) {
            push_back(*(p->data));
        }
    }

    /**
     * TODO Destructor
     */
    virtual ~list() {
        clear();
        delete head;
        delete tail;
    }

    /**
     * TODO Assignment operator
     */
    list &operator=(const list &other) {
        if (this == &other) return *this;

        clear();
        for (node *p = other.head->next; p != other.tail; p = p->next) {
            push_back(*(p->data));
        }

        return *this;
    }

    /**
     * access the first / last element
     * throw container_is_empty when the container is empty.
     */
    const T & front() const {
        if (empty()) throw container_is_empty();
        return *(head->next->data);
    }

    const T & back() const {
        if (empty()) throw container_is_empty();
        return *(tail->prev->data);
    }

    /**
     * returns an iterator to the beginning.
     */
    iterator begin() {
        return iterator(head->next, this);
    }

    const_iterator cbegin() const {
        return const_iterator(head->next, this);
    }

    /**
     * returns an iterator to the end.
     */
    iterator end() {
        return iterator(tail, this);
    }

    const_iterator cend() const {
        return const_iterator(tail, this);
    }

    /**
     * checks whether the container is empty.
     */
    virtual bool empty() const {
        return _size == 0;
    }

    /**
     * returns the number of elements
     */
    virtual size_t size() const {
        return _size;
    }

    /**
     * clears the contents
     */
    virtual void clear() {
        while (!empty()) {
            pop_front();
        }
    }

    /**
     * insert value before pos (pos may be the end() iterator)
     * return an iterator pointing to the inserted value
     * throw if the iterator is invalid
     */
    virtual iterator insert(iterator pos, const T &value) {
        if (pos.container != this) throw invalid_iterator();
        node *cur = new node(value);
        insert(pos.ptr, cur);
        return iterator(cur, this);
    }

    /**
     * remove the element at pos (the end() iterator is invalid)
     * returns an iterator pointing to the following element, if pos pointing to the last element, end() will be returned.
     * throw if the container is empty, the iterator is invalid
     */
    virtual iterator erase(iterator pos) {
        if (empty()) throw container_is_empty();
        if (pos.container != this || pos.ptr == tail) throw invalid_iterator();

        node *next_node = pos.ptr->next;
        erase(pos.ptr);
        delete pos.ptr;
        return iterator(next_node, this);
    }

    /**
     * adds an element to the end
     */
    void push_back(const T &value) {
        insert(end(), value);
    }

    /**
     * removes the last element
     * throw when the container is empty.
     */
    void pop_back() {
        if (empty()) throw container_is_empty();
        erase(--end());
    }

    /**
     * inserts an element to the beginning.
     */
    void push_front(const T &value) {
        insert(begin(), value);
    }

    /**
     * removes the first element.
     * throw when the container is empty.
     */
    void pop_front() {
        if (empty()) throw container_is_empty();
        erase(begin());
    }

    /**
     * sort the values in ascending order with operator< of T
     */
    void sort() {
        if (_size <= 1) return;

        // Collect pointers to data to avoid default constructor requirement
        T **arr = new T*[_size];
        size_t idx = 0;
        for (node *p = head->next; p != tail; p = p->next) {
            arr[idx++] = p->data;
        }

        // Sort the pointers based on the values they point to
        sjtu::sort<T*>(arr, arr + _size, [](const T *a, const T *b) { return *a < *b; });

        // Reassign data pointers to nodes
        idx = 0;
        for (node *p = head->next; p != tail; p = p->next) {
            p->data = arr[idx++];
        }

        delete[] arr;
    }

    /**
     * merge two sorted lists into one (both in ascending order)
     * compare with operator<
     * container other becomes empty after the operation
     * for equivalent elements in the two lists, the elements from *this shall always precede the elements from other
     * the order of equivalent elements of *this and other does not change.
     * no elements are copied or moved
     */
    void merge(list &other) {
        if (this == &other) return;  // merging with self does nothing

        node *p = head->next;
        node *q = other.head->next;

        while (p != tail && q != other.tail) {
            if (*(q->data) < *(p->data)) {
                // Move q before p
                node *next_q = q->next;
                // Unlink q from other
                q->prev->next = q->next;
                q->next->prev = q->prev;
                other._size--;

                // Link q before p
                q->prev = p->prev;
                q->next = p;
                p->prev->next = q;
                p->prev = q;
                _size++;

                q = next_q;
            } else {
                p = p->next;
            }
        }

        // Append remaining nodes from other
        if (q != other.tail) {
            // Link remaining nodes from other to this
            node *other_first = q;
            node *other_last = other.tail->prev;

            other_last->next = tail;
            tail->prev->next = other_first;
            other_first->prev = tail->prev;
            tail->prev = other_last;

            _size += other._size;
            other._size = 0;
        }

        // Reset other's sentinel state
        other.head->next = other.tail;
        other.tail->prev = other.head;
    }

    /**
     * reverse the order of the elements
     * no elements are copied or moved
     */
    void reverse() {
        if (_size <= 1) return;

        node *p = head->next;
        while (p != tail) {
            node *next = p->next;
            // Swap prev and next pointers
            node *tmp = p->prev;
            p->prev = p->next;
            p->next = tmp;
            p = next;
        }

        // Swap head's next and tail's prev connections
        // Before: head->next is first, tail->prev is last
        // After: head->next is old last, tail->prev is old first

        // Adjust head and tail sentinel links
        node *first = head->next;
        node *last = tail->prev;

        // Fix the sentinel links
        head->next = last;
        last->prev = head;
        tail->prev = first;
        first->next = tail;
    }

    /**
     * remove all consecutive duplicate elements from the container
     * only the first element in each group of equal elements is left
     * use operator== of T to compare the elements.
     */
    void unique() {
        if (_size <= 1) return;

        node *p = head->next;
        while (p != tail && p->next != tail) {
            if (*(p->data) == *(p->next->data)) {
                // Remove p->next
                node *to_remove = p->next;
                to_remove->prev->next = to_remove->next;
                to_remove->next->prev = to_remove->prev;
                _size--;
                delete to_remove;
            } else {
                p = p->next;
            }
        }
    }
};

}

#endif //SJTU_LIST_HPP
