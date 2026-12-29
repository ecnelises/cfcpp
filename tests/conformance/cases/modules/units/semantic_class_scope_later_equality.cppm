export module semantic_class_scope_later_equality;
export template<class T> struct X {
  using S = X;
  bool operator==(const X &) const noexcept(::X<T>::ok) = default;
  static constexpr bool ok = sizeof(T) == 4;
};
