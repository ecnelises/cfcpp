export module semantic_class_scope_parameter_static;
export template<class T> struct X {
  static constexpr bool v = false;
  static int f(T v) noexcept(sizeof(v) == 4) { return 0; }
};
