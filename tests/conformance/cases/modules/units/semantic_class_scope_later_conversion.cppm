export module semantic_class_scope_later_conversion;
export template<class T> struct X {
  using S = X;
  operator int() const noexcept(X::ok) { return 42; }
  static constexpr bool ok = sizeof(T) == 4;
};
