export module semantic_class_scope_parameter_overlap;
export template<class T> struct X {
  static constexpr bool ok = true;
  int f(int ok) const noexcept(X::ok) { return ok; }
};
