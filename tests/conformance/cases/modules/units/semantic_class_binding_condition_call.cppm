export module semantic_class_binding_condition_call;
export template<class T> struct X {
  int f() const noexcept(X::test()) { return 42; }
  static constexpr bool test() { return sizeof(T) == 4; }
};
