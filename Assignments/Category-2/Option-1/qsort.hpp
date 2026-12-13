#pragma once

#include <stdexcept>
#include <utility>

template <typename T>
using FCompare = bool (*)(const T &, const T &) noexcept;

template <typename T>
void QuickSortInternal(T **array, int first, int last,
                    FCompare<T> compare) {
    // Sort the half-open range [first, last).
    while (last - first > 1) {
        T *pivot = array[first + (last - first) / 2];
        int lower = first;
        int current = first;
        int upper = last;

        // Partition into values less than, equal to, and greater than pivot.
        while (current < upper) {
            if (compare(*array[current], *pivot)) {
                std::swap(array[lower++], array[current++]);
            } else if (compare(*pivot, *array[current])) {
                std::swap(array[current], array[--upper]);
            } else {
                ++current;
            }
        }

        // Recurse on the smaller partition to limit stack depth.
        if (lower - first < last - upper) {
            QuickSortInternal(array, first, lower, compare);
            first = upper;
        } else {
            QuickSortInternal(array, upper, last, compare);
            last = lower;
        }
    }
}


// TODO: Rename to Sort and pass strategy as a function pointer to support
// different sorting algorithms.
template <typename T>
void QuickSort(T **array, int size, FCompare<T> compare) {
    if (compare == nullptr || (array == nullptr && size != 0)) {
        throw std::invalid_argument("Invalid array or comparator");
    }

    QuickSortInternal(array, 0, size, compare);
}