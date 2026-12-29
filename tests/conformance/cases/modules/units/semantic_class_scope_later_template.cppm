export module semantic_class_scope_later_template;
export template<class T> struct X {
  using S = X;
  template<class U> static int f() noexcept(::X<T>::ok && sizeof(U) == 1) {
    return 1;
  }
  static constexpr bool ok = sizeof(T) == 4;
};
