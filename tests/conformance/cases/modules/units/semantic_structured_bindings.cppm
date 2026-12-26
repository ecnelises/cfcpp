export module semantic_structured_bindings;

export struct Pair {
  int a;
  int b;
};

export template <class T> constexpr int sum_pair(T p) {
  auto [x, y] = p;
  return x + y;
}

export template <class T> constexpr void swap_fields(T &p) {
  auto &[x, y] = p;
  auto tmp = x;
  x = y;
  y = tmp;
}

export template <class T> constexpr int sum_array(const T &a) {
  const auto &[x, y] = a;
  return int(x + y);
}

export template <class T> struct Box {
  T first;
  T second;
  constexpr T sum() const {
    auto [x, y] = *this;
    return x + y;
  }
  constexpr void add_to(T d) {
    auto &[x, y] = *this;
    x += d;
    y += d;
  }
};

export template <class T> constexpr int sum_pairs(const T &items) {
  int total = 0;
  for (const auto &[k, v] : items) {
    total += int(k + v);
  }
  return total;
}

export template <class T> constexpr void bump_pairs(T &items) {
  for (auto &[k, v] : items) {
    k += 1;
    v += 2;
  }
}
