export module semantic_class_scope_default_constraint;
export template<class T> struct X {
  using S = X;
  static constexpr bool ok = sizeof(T) == 4;
  template<bool B = ok>
  static int f()
    requires B
  {
    return 42;
  }
};
