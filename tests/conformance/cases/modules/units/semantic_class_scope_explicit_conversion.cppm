export module semantic_class_scope_explicit_conversion;
export template<class T> struct X {
  using S = X;
  static constexpr bool ok = sizeof(T) == 4;
  explicit(X<T>::ok) operator int() const { return 21; }
};
