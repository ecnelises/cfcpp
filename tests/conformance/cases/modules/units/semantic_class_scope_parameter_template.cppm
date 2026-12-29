export module semantic_class_scope_parameter_template;
export template<class T> struct X {
  static constexpr bool v = false;
  template<class U> int f(U v) const noexcept(sizeof(v) == 4) { return 0; }
};
