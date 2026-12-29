export module semantic_class_binding_later_self;
export template<class T> struct X {
  int f(int k = Y::seed) { return k; }
  using Y = X;
  static constexpr T seed = 42;
};
