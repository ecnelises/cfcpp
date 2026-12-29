export module semantic_class_scope_parameter_assignment;
export template<class T> struct X {
  static constexpr bool v = false;
  T a;
  X &operator=(const X &v) noexcept(sizeof(v) == sizeof(T)) = default;
};
