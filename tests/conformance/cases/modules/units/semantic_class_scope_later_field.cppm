export module semantic_class_scope_later_field;
export template<class T> struct X {
  int f() const noexcept(sizeof(v) == 4) { return 0; }
  T v;
};
