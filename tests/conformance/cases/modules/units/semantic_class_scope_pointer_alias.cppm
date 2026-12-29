export module semantic_class_scope_pointer_alias;
export template<class T> struct X {
  using S = X;
  static constexpr S *p = nullptr;
  int f() const { return p ? 1 : 42; }
};
