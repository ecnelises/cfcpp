export module semantic_mutating_methods;

export template <class T> struct Accumulator {
  T total{};
  int count{};
  constexpr void add(T x) {
    total += x;
    ++count;
  }
  constexpr void reset(T init = 0) {
    total = init;
    count = 0;
  }
  constexpr void clamp_min(T lo) {
    if (total < lo)
      total = lo;
  }
  constexpr T add_and_get(T x) {
    total += x;
    count++;
    return total;
  }
  constexpr T get() const { return total; }
  constexpr int steps() const { return count; }
};

export template <class T> constexpr void add_to(T *dst, T delta) {
  *dst += delta;
}

export template <class T> constexpr void bump_if_pos(T *dst, T delta) {
  if (delta > 0)
    *dst += delta;
}
