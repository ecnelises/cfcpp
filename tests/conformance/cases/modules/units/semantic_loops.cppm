export module semantic_loops;

export template <class T> constexpr T gcd_t(T a, T b) {
  while (b != 0) {
    T t = a % b;
    a = b;
    b = t;
  }
  return a;
}

export template <class T>
constexpr T sum_skip_even_until(T n, T limit) {
  T s = 0;
  for (T i = 0; i < n; ++i) {
    if (i >= limit)
      break;
    if (i % 2 == 0)
      continue;
    s += i;
  }
  return s;
}

export template <class T> constexpr T expr_init_sum(T n) {
  T s = 0;
  T i = 0;
  for (i = 1; i <= n; ++i)
    s += i;
  return s;
}

export template <class T> constexpr T open_cond_find(T target) {
  for (T i = 0;; ++i) {
    if (i == target)
      return i;
  }
  return -1;
}

export template <class T> struct LoopBox {
  T acc{};
  constexpr LoopBox(T n) : acc(0) {
    for (T i = 1; i <= n; ++i)
      acc += i;
  }
  constexpr T step_sum(T k) {
    while (k > 0) {
      acc += k;
      --k;
    }
    return acc;
  }
};
