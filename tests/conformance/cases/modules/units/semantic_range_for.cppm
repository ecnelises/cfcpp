export module semantic_range_for;

export template <class T, int N> struct FixedSpan {
  T data[N] = {};
  constexpr T *begin() { return &data[0]; }
  constexpr T *end() { return &data[0] + N; }
  constexpr const T *begin() const { return &data[0]; }
  constexpr const T *end() const { return &data[0] + N; }
  constexpr void add_all(T delta) {
    for (auto &x : data)
      x += delta;
  }
  constexpr T sum_filtered(T skip, T stop) const {
    T total = 0;
    for (const auto &x : data) {
      if (x == skip)
        continue;
      if (x == stop)
        break;
      total += x;
    }
    return total;
  }
};

export template <class T> constexpr int sum_range(const T &r) {
  auto total = 0;
  for (auto x : r)
    total += x;
  return total;
}
