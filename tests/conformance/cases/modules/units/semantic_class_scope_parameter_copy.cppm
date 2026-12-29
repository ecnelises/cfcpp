export module semantic_class_scope_parameter_copy;
export template<class T> struct X {
  static constexpr bool v = false;
  T a;
  X() {}
  X(const X &v) noexcept(sizeof(v) == sizeof(T)) = default;
};
