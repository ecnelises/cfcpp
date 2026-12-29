export module semantic_class_binding_bound_alias;
export template<class T> struct X {
  using S = X;
  static constexpr int ok = 42;
  using A = int[S::ok];
  int f() const { return sizeof(A) / sizeof(int); }
};
