export module semantic_class_scope_pointer_field;
export template<class T> struct X {
  X *q;
  int f() const { return q ? 1 : 42; }
};
