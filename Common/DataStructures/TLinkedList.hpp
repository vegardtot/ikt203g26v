#pragma once
#include "../DebugUtils.h" // For debugText function
#include "TCollection.hpp" // Your base collection class
#include "TNode.hpp"       // Your node class
#include <functional>      // For std::function
#include <stdexcept>       // For std::runtime_error
#include <string>          // For std::to_string

/**
 * @file   TLinkedList.hpp
 * @brief  Dear student, this file contains the definition of the TLinkedList
 * class template, which serves as a doubly-linked list implementation for
 * storing elements of type T. You will create this as a template class
 * typically holding methods for appending, prepending, searching, and iterating
 * over elements. Type of linked list is op to you, you must clean (delete) your
 * data yourself so be wize about the type of T you choose to use. I recommend
 * to implenet a "isOwner" boolean variable to determine if the list is
 * responsible for deleting the data or not. Please ask for help in Discord if
 * you have any questions or need assistance with the implementation.
 * @tparam T The type of elements stored in the linked list.
 */

template <typename T> class TLinkedList final : public TCollection {
    using IterFunc = void (*)(T *);
    using SearchFunc = bool (*)(T *, void *);
    using CompareFunc = bool (*)(const T &, const T &) noexcept;

  public:
    TLinkedList(bool isOwner = true)
        : m_isOwner(isOwner), m_head(new TNode<T>()), m_tail(m_head) {}

    ~TLinkedList() {
        Clear();
        delete m_head;
    }

    void Append(T *data) {
        if (data == nullptr) {
            Debug::LogError("Attempted to append null data to the list");
            throw std::invalid_argument("Cannot append null data to the list");
        }

        TNode<T> *newNode = new TNode<T>(data);
        m_tail->next = newNode;
        newNode->prev = m_tail;
        m_tail = newNode;
        ++m_size;
    }

    void Prepend(T *data) {
        if (data == nullptr) {
            Debug::LogError("Attempted to prepend null data to the list");
            throw std::invalid_argument("Cannot prepend null data to the list");
        }

        TNode<T> *newNode = new TNode<T>(data);
        newNode->next = m_head->next;
        if (m_head->next != nullptr) {
            m_head->next->prev = newNode;
        }
        m_head->next = newNode;
        newNode->prev = m_head;
        if (m_tail == m_head) {
            m_tail = newNode;
        }
        ++m_size;
    }

    T *GetAtIndex(int index) const { return GetNodeAtIndex(index)->data; }

    // Removes the node without deleting the underlying data.
    // Caller is responsible for managing the data.
    T *RemoveAtIndex(int index) { return RemoveNode(GetNodeAtIndex(index)); }

    T *Search(SearchFunc filter, void *context) const {
        T *found = nullptr;
        ForEachWhile([filter, context, &found](TNode<T> *node) {
            if (filter(node->data, context)) {
                found = node->data;
                return false; // stop iteration
            }
            return true;
        });
        return found;
    }

    void Iterate(IterFunc action) const {
        ForEach([action](TNode<T> *node) { action(node->data); });
    }

    // Overload of Iterate to accept lambdas or functors with captures.
    template <typename Action> void Iterate(Action action) const {
        ForEach([&action](TNode<T> *node) { action(node->data); });
    }

    template <typename Action> void IterateBackward(Action action) const {
        for (TNode<T> *node = m_tail; node != m_head; node = node->prev)
            action(node->data);
    }

    void MergeSort(CompareFunc compare) {
        if (compare == nullptr) {
            Debug::LogError("Tried to sort with a null comparator");
            throw std::invalid_argument("Comparator cannot be null");
        }

        if (m_size < 2) {
            return;
        }

        m_head->next = MergeSortNodes(m_head->next, compare);

        // Rebuild backward links and the tail after sorting.
        TNode<T> *previous = m_head;
        for (TNode<T> *node = m_head->next; node != nullptr;
             node = node->next) {
            node->prev = previous;
            previous = node;
        }
        m_tail = previous;
    }

    int GetSize() const override { return m_size; }

    bool IsEmpty() const override { return m_size == 0; }

    void Clear() override {
        ForEach([this](TNode<T> *node) {
            T *data = RemoveNode(node);
            if (m_isOwner) {
                delete data;
            }
        });
    }

  private:
    /* The internal iterators use templates to allow
     * callbacks with captures. No need to pass context pointers
     * as lambdas can capture variables directly.
     */

    // Iterates the whole list or until callback returns false.
    // Potentially returning early.
    template <typename IteratorFunc>
    void ForEachWhile(IteratorFunc callback) const {
        for (TNode<T> *current = m_head->next; current != nullptr;) {
            TNode<T> *next =
                current->next; // Capture next before callback in case the
                               // function invalidates the current node.
            if (!callback(current)) {
                break;
            }
            current = next;
        }
    }

    // Iterates the list and calls the callback for each node.
    template <typename IteratorFunc> void ForEach(IteratorFunc callback) const {
        ForEachWhile([&](TNode<T> *node) {
            callback(node);
            return true; // Continue iterating until the end of the list.
        });
    }

    TNode<T> *GetNodeAtIndex(int index) const {
        if (index < 0 || index >= m_size) {
            Debug::LogError("Tried to access out of bounds index: " +
                            std::to_string(index));
            throw std::out_of_range("Index out of bounds");
        }

        TNode<T> *found = nullptr;
        int currentIndex = 0;

        ForEachWhile([&](TNode<T> *node) {
            if (currentIndex == index) {
                found = node;
                return false; // Stop iteration
            }
            ++currentIndex;
            return true;
        });

        return found;
    }

    // Removes the node without deleting the underlying data.
    // Caller is responsible for deleting the data if m_isOwner is true.
    T *RemoveNode(TNode<T> *node) {
        node->prev->next = node->next;

        if (node->next != nullptr) {
            node->next->prev = node->prev;
        } else {
            m_tail = node->prev;
        }

        T *data = node->data;
        delete node;
        --m_size;
        return data;
    }

    TNode<T> *MergeSortNodes(TNode<T> *first, CompareFunc compare) {
        if (first == nullptr || first->next == nullptr) {
            return first;
        }

        // Split the chain into two roughly equal halves.
        TNode<T> *slow = first;
        TNode<T> *fast = first->next;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        TNode<T> *second = slow->next;
        slow->next = nullptr;

        first = MergeSortNodes(first, compare);
        second = MergeSortNodes(second, compare);
        return MergeNodes(first, second, compare);
    }

    TNode<T> *MergeNodes(TNode<T> *left, TNode<T> *right, CompareFunc compare) {
        TNode<T> *merged = nullptr;
        TNode<T> **next = &merged;

        while (left != nullptr && right != nullptr) {
            // Choose left on equal keys to preserve their original order.
            if (compare(*right->data, *left->data)) {
                *next = right;
                right = right->next;
            } else {
                *next = left;
                left = left->next;
            }
            next = &((*next)->next);
        }

        *next = left != nullptr ? left : right;
        return merged;
    }

    bool m_isOwner = true;
    TNode<T> *m_head = nullptr;
    TNode<T> *m_tail = nullptr;
    int m_size = 0;
};