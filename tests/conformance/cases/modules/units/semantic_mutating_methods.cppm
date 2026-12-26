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
  constexpr void apply_step(T lo, T delta) {
    if (total < lo)
      total = lo;
    else
      total += delta;
    ++count;
  }
  constexpr T add_abs_and_get(T x) {
    if (x > 0) {
      total += x;
    } else {
      total -= x;
    }
    ++count;
    return total;
  }
  constexpr void skip_zero_add(T x) {
    if (x == 0)
      return;
    total += x;
    ++count;
  }
  constexpr void count_neg_only(T x) {
    if (x < 0) {
      ++count;
      return;
    }
    total += x;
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
