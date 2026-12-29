export module semantic_class_scope_later_function;
export template<class T> struct X {
  int f() const noexcept(ok()) { return 0; }
  static constexpr bool ok() { return sizeof(T) == 4; }
};
