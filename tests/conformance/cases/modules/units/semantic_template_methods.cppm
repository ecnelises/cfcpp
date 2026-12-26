export module semantic_template_methods;

export template <class T, int Scale = 2> struct Scaled {
  constexpr T apply(T bonus) const { return v * Scale + bonus; }
  static constexpr unsigned long width() { return sizeof(T) * Scale; }
  static consteval int tag() { return Scale * 10; }
  inline T doubled() const { return v + v; }
  T v;
};

export template <class T> struct PairBox {
  T a;
  T b;
  constexpr T max_elem() const { return a > b ? a : b; }
};
