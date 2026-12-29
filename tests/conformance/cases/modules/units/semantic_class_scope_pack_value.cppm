export module semantic_class_scope_pack_value;
export template<class... T> struct X {
  static constexpr int V = 42;
  int f() const { return X<T...>::V; }
};
