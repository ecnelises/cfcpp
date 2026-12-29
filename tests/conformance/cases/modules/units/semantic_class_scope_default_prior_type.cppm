export module semantic_class_scope_default_prior_type;
export template<class T> struct X {
  using S = X;
  static constexpr int K = 38 + sizeof(T);
  template<class U = T, int M = X<T>::K + sizeof(U)> static int f() {
    return M;
  }
};
