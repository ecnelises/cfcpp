export module semantic_class_binding_assertion_alias;
export template<class T> struct X {
  using S = X;
  static constexpr bool ok = true;
  static_assert(S::ok);
};
