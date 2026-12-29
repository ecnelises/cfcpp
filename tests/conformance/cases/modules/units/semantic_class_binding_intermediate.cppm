export module semantic_class_binding_intermediate;
export template<class T> struct X {
  static constexpr int n = sizeof(T);
  static constexpr auto k = n + 1;
  static constexpr auto a = k + 1;
  using A = T[a];
  int f() const { return sizeof(A); }
};
