export module semantic_class_scope_default_qualified_false;
export template<class T> struct X {
  using S = X;
  static constexpr bool ok = sizeof(T) == 4;
  template<bool B = ::X<T>::ok>
  static int f()
    requires B
  {
    return 42;
  }
};
