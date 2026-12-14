#pragma once

#include <functional>
#include <stdexcept>

template <typename T, typename Key, typename GetKey>
T *BinarySearch(T **array, int size, const Key &target, GetKey getKey) {
    if (size < 0 || (array == nullptr && size > 0)) {
        throw std::invalid_argument("Invalid array or size");
    }

    std::less<> less;
    int left = 0;
    int right = size; // Exclusive

    // Find the first element whose key is not less than target.
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (less(getKey(*array[mid]), target)) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }

    if (left < size && !less(target, getKey(*array[left]))) {
        return array[left];
    }
    return nullptr;
}