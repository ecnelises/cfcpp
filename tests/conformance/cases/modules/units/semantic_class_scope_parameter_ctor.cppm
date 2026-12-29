export module semantic_class_scope_parameter_ctor;
export template<class T> struct X {
  static constexpr bool v = false;
  X(T v) noexcept(sizeof(v) == 4) {}
};
