export module semantic_class_binding_bound_alignment;
export template<class T> struct X {
  static constexpr int n = sizeof(T);
  static constexpr int m = n * 2;
  alignas(X::m) T a[n];
};
