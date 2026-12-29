export module semantic_class_scope_parameter_equality;
export template<class T> struct X {
  static constexpr bool v = false;
  T a;
  bool operator==(const X &v) const noexcept(sizeof(v) == sizeof(T)) = default;
};
