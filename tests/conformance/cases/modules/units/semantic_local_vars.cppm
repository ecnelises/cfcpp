export module semantic_local_vars;

export template <class T> constexpr T hyp_sq(T a, T b) {
  const T aa = a * a;
  const T bb = b * b;
  return aa + bb;
}

export template <class T> constexpr int ce_local(T x) {
  constexpr int k = sizeof(T);
  if constexpr (k >= 4)
    return static_cast<int>(x) + k;
  else
    return static_cast<int>(x);
}

export template <class T> struct Acc {
  T base;
  constexpr T compute(T v) const {
    const auto scaled = v * 2;
    const T total = base + scaled;
    return total;
  }
};

export constexpr int clamp_abs(int x) {
  const int v = x < 0 ? -x : x;
  if (v > 10)
    return 10;
  return v;
}
