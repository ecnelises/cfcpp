export module semantic_class_scope_value_head;
export template<int N> struct X {
  static constexpr int V = N;
  int f() const { return X<N>::V; }
};
