export module semantic_class_binding_two_bounds;
export template<class T> struct X {
  static constexpr auto n = sizeof(T);
  using A = T[n];
  using B = A[2];
  B b;
};
