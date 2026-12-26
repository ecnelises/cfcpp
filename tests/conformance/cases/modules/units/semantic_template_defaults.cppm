export module semantic_template_defaults;

export template <class T, int Base = 10>
struct Counter {
  T v;
  constexpr Counter(T x = Base) : v(x) {}
  constexpr T plus(T d = 2, int mul = 1) const { return v + d * mul; }
};

export template <class T>
constexpr T shift(T x, int by = 2) {
  return x + by;
}

export template <class T, int K = 3>
constexpr T scale_add(T x, T extra = K) {
  return x * K + extra;
}
