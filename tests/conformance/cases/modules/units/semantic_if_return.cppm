export module semantic_if_return;

export template <class T> constexpr T clamp_min(T v, T lo) {
  if (v < lo)
    return lo;
  return v;
}

export template <class T> constexpr int classify(T x) {
  if (x < 0)
    return -1;
  else if (x > 0)
    return 1;
  else
    return 0;
}

export struct Big {
  constexpr int big_val() const { return 30; }
  int pad[4]{};
};

export struct Small {
  constexpr int small_val() const { return 12; }
  char c{};
};

export template <class T> constexpr int dispatch_size(const T &x) {
  if constexpr (sizeof(T) > 4) {
    return x.big_val();
  } else {
    return x.small_val();
  }
}

export template <class T> struct OrderedPair {
  T a;
  T b;
  constexpr OrderedPair ordered() const {
    if (a <= b)
      return {a, b};
    return {b, a};
  }
};

export constexpr int abs_val(int x) {
  if (x < 0)
    return -x;
  return x;
}
