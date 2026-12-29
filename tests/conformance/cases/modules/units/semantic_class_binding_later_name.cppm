export module semantic_class_binding_later_name;
export template<class T> struct X {
  static constexpr int x = 42;
  int f(int k = x, T x = 1) { return k; }
};
