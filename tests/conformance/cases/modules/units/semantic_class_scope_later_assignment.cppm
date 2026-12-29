export module semantic_class_scope_later_assignment;
export template<class T> struct X {
  using S = X;
  X &operator=(const X &) noexcept(S::ok) = default;
  static constexpr bool ok = sizeof(T) == 4;
};
