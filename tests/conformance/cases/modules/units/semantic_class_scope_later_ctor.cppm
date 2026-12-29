export module semantic_class_scope_later_ctor;
export template<class T> struct X {
  using S = X;
  X() noexcept(S::ok) {}
  static constexpr bool ok = sizeof(T) == 4;
};
