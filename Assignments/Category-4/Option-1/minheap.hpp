#pragma once

#include <stdexcept>


template <typename T> class TMinHeap {
	using FCompare = bool (*)(const T &, const T &) noexcept;

  public:
	TMinHeap(FCompare compare, bool isOwner = true,
			 int initialCapacity = 16)
		: m_compare(compare), m_isOwner(isOwner),
		  m_capacity(initialCapacity > 0 ? initialCapacity : 16),
		  m_items(new T *[m_capacity]) {
		if (m_compare == nullptr) {
			throw std::invalid_argument("Min-heap comparator cannot be null");
		}
	}

	~TMinHeap() {
		Clear();
		delete[] m_items;
	}

	void Push(T *item) {
		if (item == nullptr) {
			throw std::invalid_argument("Cannot push null item into min-heap");
		}

		EnsureCapacity();
		m_items[m_size] = item;
		SiftUp(m_size);
		++m_size;
	}

	T *PopMin() {
		if (m_size == 0) {
			return nullptr;
		}

		T *root = m_items[0];
		--m_size;

		if (m_size > 0) {
			m_items[0] = m_items[m_size];
			SiftDown(0);
		}

		m_items[m_size] = nullptr;
		return root;
	}

	T *PeekMin() const { return m_size == 0 ? nullptr : m_items[0]; }

	int GetSize() const { return m_size; }

	bool IsEmpty() const { return m_size == 0; }

	void Clear() {
		if (m_isOwner) {
			for (int i = 0; i < m_size; ++i) {
				delete m_items[i];
				m_items[i] = nullptr;
			}
		} else {
			// Reset stale pointers.
			for (int i = 0; i < m_size; ++i) {
				m_items[i] = nullptr;
			}
		}

		m_size = 0;
	}

  private:
    // Helper function to compare two items based on provided callback.
	bool IsHigherPriority(int leftIndex, int rightIndex) const {
		return m_compare(*m_items[leftIndex], *m_items[rightIndex]);
	}

	void SiftUp(int index) {
		while (index > 0) {
			int parentIndex = (index - 1) / 2;
			if (!IsHigherPriority(index, parentIndex)) {
				break;
			}

			T *temp = m_items[parentIndex];
			m_items[parentIndex] = m_items[index];
			m_items[index] = temp;
			index = parentIndex;
		}
	}

	void SiftDown(int index) {
		while (true) {
			int left = index * 2 + 1;
			int right = left + 1;
			int best = index;

			if (left < m_size && IsHigherPriority(left, best)) {
				best = left;
			}
			if (right < m_size && IsHigherPriority(right, best)) {
				best = right;
			}

			if (best == index) {
				break;
			}

			T *temp = m_items[index];
			m_items[index] = m_items[best];
			m_items[best] = temp;
			index = best;
		}
	}

	// Preallocates more space for the heap if needed.
    // Instead of resizing the array every time an item is added, we double the
    // capacity when needed.
	void EnsureCapacity() {
		if (m_size < m_capacity) {
			return;
		}

		// Naive strategy, copy all items to a new array and free the old one.
        // This always assumes we need to relocate the array in memory, 
		// which is not always the case. For example fixed buffer allocators or page
		// allocators may not need to relocate the array.
		// A simpler approach could be the C allocator using realloc.
		int newCapacity = m_capacity * 2;
		T **newItems = new T *[newCapacity];

		for (int i = 0; i < m_size; ++i) {
			newItems[i] = m_items[i];
		}

		delete[] m_items;
		m_items = newItems;
		m_capacity = newCapacity;
	}

	FCompare m_compare = nullptr;
	bool m_isOwner = true;
	int m_capacity = 0;
	int m_size = 0;
	T **m_items = nullptr; // Dynamic buffer to store pointers.
};
