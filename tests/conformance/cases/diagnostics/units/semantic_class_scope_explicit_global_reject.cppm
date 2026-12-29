export module semantic_class_scope_explicit_global_reject;
export template<class T> struct X {
  using S = X;
  static constexpr bool ok = sizeof(T) == 4;
  int a;
  explicit(::X<T>::ok) X(int n) : a(n) {}
};
