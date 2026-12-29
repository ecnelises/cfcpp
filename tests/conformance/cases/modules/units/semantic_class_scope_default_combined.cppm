export module semantic_class_scope_default_combined;
export template<class T> struct X {
  T n;
  static constexpr int k = 34;
  template<class U = X, int N = X::k + sizeof(U)> static int f() {
    return N + sizeof(U);
  }
};
