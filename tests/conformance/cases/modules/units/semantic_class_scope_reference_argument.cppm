export module semantic_class_scope_reference_argument;
export template<class T> struct X {
  int f(const ::X<T> &x) const { return 42; }
};
