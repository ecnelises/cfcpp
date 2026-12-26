export module semantic_operators;

export template <class T> struct Accum {
  T v = 0;
  constexpr Accum &operator+=(T x) {
    v += x;
    return *this;
  }
  constexpr Accum &operator-=(T x) {
    v -= x;
    return *this;
  }
  constexpr Accum &operator++() {
    ++v;
    return *this;
  }
  constexpr Accum operator++(int) {
    Accum prev = *this;
    ++v;
    return prev;
  }
  constexpr T &get() { return v; }
  constexpr const T &get() const { return v; }
  constexpr T *operator->() { return &v; }
  constexpr const T *operator->() const { return &v; }
  constexpr const Accum *self_ptr() const { return this; }
  constexpr T self_val() const { return (*this).v; }
};

export template <class T> struct PairBuf {
  T data[2] = {0, 0};
  constexpr T &operator[](int i) { return data[i]; }
  constexpr const T &operator[](int i) const { return data[i]; }
};

export template <class T> constexpr T &pick_ref(bool first, T &a, T &b) {
  if (first)
    return a;
  return b;
}

#if __cplusplus >= 202302L
export template <class T> struct StaticOps {
  static constexpr T operator()(T a, T b) { return a + b; }
  static constexpr T operator[](T a, T b) { return a * b; }
};
#endif
