export module semantic_class_scope_later_layout;
export template<class T> struct X {
  int f() const noexcept(sizeof(X) == sizeof(T)) { return 0; }
  T a;
};
