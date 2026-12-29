export module semantic_class_scope_later_copy;
export template<class T> struct X {
  using S = X;
  X() {}
  X(const X &) noexcept(ok) = default;
  static constexpr bool ok = sizeof(T) == 4;
};
