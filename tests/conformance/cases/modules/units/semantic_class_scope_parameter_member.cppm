export module semantic_class_scope_parameter_member;
export template<class T> struct X {
  static constexpr bool v = false;
  int f(T v) const noexcept(sizeof(v) == 4) { return 0; }
};
