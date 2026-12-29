export module semantic_class_scope_default_override;
export template<class T> struct X {
  using S = X;
  static constexpr int K = 38 + sizeof(T);
  template<int M = S::K> static int f() { return M; }
};
