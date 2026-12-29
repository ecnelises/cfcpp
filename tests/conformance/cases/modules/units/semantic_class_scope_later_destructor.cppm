export module semantic_class_scope_later_destructor;
export template<class T> struct X {
  using S = X;
  ~X() noexcept(X::ok) {}
  static constexpr bool ok = sizeof(T) == 4;
};
