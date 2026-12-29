export module semantic_class_scope_parameter_friend;
export template<class T> struct X {
  static constexpr bool v = false;
  T a;
  friend bool operator==(const X &x,
                         const X &v) noexcept(sizeof(v) == sizeof(x)) = default;
};
