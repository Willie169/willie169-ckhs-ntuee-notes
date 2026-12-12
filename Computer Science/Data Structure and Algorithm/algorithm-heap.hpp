#pragma once // algorithm-heap.hpp

#include <concepts>
#include <cstddef>
#include <functional>
#include <iterator>
#include <type_traits>

namespace mystd {

template <std::random_access_iterator It, class Comp>
  requires std::sortable<It, Comp>
constexpr void push_heap(It first, It last, Comp comp) {
  std::iter_difference_t<It> index = last - first - 1;
  while (index > 0) {
    std::iter_difference_t<It> parent = (index - 1) / 2;
    if (comp(*(first + parent), *(first + index))) {
      std::iter_swap(first + parent, first + index);
      index = parent;
    } else {
      break;
    }
  }
}

template <std::random_access_iterator It>
  requires std::sortable<It, std::less<>>
constexpr void push_heap(It first, It last) {
  push_heap(first, last, std::less{});
}

template <std::random_access_iterator It, class Comp>
  requires std::sortable<It, Comp>
constexpr void _percolate_down_heap(It first, It last,
                                    std::iter_difference_t<It> root,
                                    Comp comp) {
  while (true) {
    std::iter_difference_t<It> size = last - first;
    std::iter_difference_t<It> largest = root;
    std::iter_difference_t<It> left = 2 * root + 1;
    std::iter_difference_t<It> right = 2 * root + 2;
    if (left < size && comp(*(first + largest), *(first + left))) {
      largest = left;
    }
    if (right < size && comp(*(first + largest), *(first + right))) {
      largest = right;
    }
    if (largest != root) {
      std::iter_swap(first + root, first + largest);
      root = largest;
    } else {
      break;
    }
  }
}

template <std::random_access_iterator It, class Comp>
  requires std::sortable<It, Comp>
constexpr void pop_heap(It first, It last, Comp comp) {
  if (last - first <= 1) {
    return;
  }
  std::iter_swap(first, last - 1);
  _percolate_down_heap(first, last - 1, 0, comp);
}

template <std::random_access_iterator It>
  requires std::sortable<It, std::less<>>
constexpr void pop_heap(It first, It last) {
  pop_heap(first, last, std::less{});
}

template <std::random_access_iterator It, class Comp>
  requires std::sortable<It, Comp>
constexpr void make_heap(It first, It last, Comp comp) {
  for (std::iter_difference_t<It> i = (last - first) / 2; i-- > 0;) {
    _percolate_down_heap(first, last, i, comp);
  }
}

template <std::random_access_iterator It>
  requires std::sortable<It, std::less<>>
constexpr void make_heap(It first, It last) {
  make_heap(first, last, std::less{});
}

template <std::random_access_iterator It, class Comp>
  requires std::sortable<It, Comp>
constexpr void sort_heap(It first, It last, Comp comp) {
  while (last - first > 1) {
    pop_heap(first, last, comp);
    --last;
  }
}

template <std::random_access_iterator It>
  requires std::sortable<It, std::less<>>
constexpr void sort_heap(It first, It last) {
  sort_heap(first, last, std::less{});
}

template <std::random_access_iterator It, class Comp>
  requires std::sortable<It, Comp>
constexpr bool is_heap(It first, It last, Comp comp) {
  std::iter_difference_t<It> size = last - first;
  for (std::iter_difference_t<It> i = 0; i <= (size - 2) / 2; ++i) {
    std::iter_difference_t<It> left = 2 * i + 1;
    std::iter_difference_t<It> right = 2 * i + 2;
    if (left < size && comp(*(first + i), *(first + left))) {
      return false;
    }
    if (right < size && comp(*(first + i), *(first + right))) {
      return false;
    }
  }
  return true;
}

template <std::random_access_iterator It>
  requires std::sortable<It, std::less<>>
constexpr void is_heap(It first, It last) {
  is_heap(first, last, std::less{});
}

template <std::random_access_iterator It, class Comp>
  requires std::sortable<It, Comp>
constexpr It is_heap_until(It first, It last, Comp comp) {
  std::iter_difference_t<It> size = last - first;
  for (std::iter_difference_t<It> i = 0; i <= (size - 2) / 2; ++i) {
    std::iter_difference_t<It> left = 2 * i + 1;
    std::iter_difference_t<It> right = 2 * i + 2;
    if (left < size && comp(*(first + i), *(first + left))) {
      return first + left;
    }
    if (right < size && comp(*(first + i), *(first + right))) {
      return first + right;
    }
  }
  return last;
}

template <std::random_access_iterator It>
  requires std::sortable<It, std::less<>>
constexpr void is_heap_until(It first, It last) {
  is_heap_until(first, last, std::less{});
}

} // namespace mystd
