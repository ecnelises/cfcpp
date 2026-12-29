export module semantic_class_scope_later_type;
export template<class T> struct X {
  int f() const noexcept(sizeof(A) == 4) { return 0; }
  using A = T;
};
