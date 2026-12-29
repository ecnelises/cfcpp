export module semantic_class_scope_parameter_pack;
export template<class T> struct X {
  static constexpr bool v = false;
  template<class... U> int f(U... v) const noexcept(sizeof...(v) == 2) {
    return 0;
  }
};
