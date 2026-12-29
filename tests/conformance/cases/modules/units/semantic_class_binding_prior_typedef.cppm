export module semantic_class_binding_prior_typedef;
export template<class T> struct X {
  using A = T;
  static constexpr int n = sizeof(A);
  typedef T B[n];
  static constexpr int k = sizeof(B);
};
