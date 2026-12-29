export module semantic_class_scope_pointer_static;
export template<class T> struct X {
  static constexpr X *q = nullptr;
  int f() const { return q ? 1 : 42; }
};
