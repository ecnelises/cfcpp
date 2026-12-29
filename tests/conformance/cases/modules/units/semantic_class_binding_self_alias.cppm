export module semantic_class_binding_self_alias;
export template<class T> struct X {
  using R = X;
  static constexpr int n = 4;
  using A = T[R::n];
  using B = A;
  static constexpr int m = sizeof(B);
};
