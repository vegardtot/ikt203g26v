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
    // Iterates the list until callback returns false.
    // Potentially returning early.
    template <typename Callback> void ForEachWhile(Callback callback) const {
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
            return true;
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

    bool m_isOwner = true;
    TNode<T> *m_head = nullptr;
    TNode<T> *m_tail = nullptr;
    int m_size = 0;
};