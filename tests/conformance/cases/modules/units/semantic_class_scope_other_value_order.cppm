export module semantic_class_scope_other_value_order;
export template<int N, int M> struct X {
  static constexpr int V = N;
  int f() const { return X<M, N>::V; }
};
