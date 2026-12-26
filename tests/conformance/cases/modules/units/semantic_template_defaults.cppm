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

export template <class R = int, class U>
constexpr R converted(U x) {
  return static_cast<R>(x);
}

export template <class T = int, class... Us> struct Convert {
  template <class R = T, class U> constexpr R to(U x) const {
    return static_cast<R>(x);
  }
  constexpr int count() const { return static_cast<int>(sizeof...(Us)); }
};
