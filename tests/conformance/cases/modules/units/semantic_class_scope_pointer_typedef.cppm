export module semantic_class_scope_pointer_typedef;
export template<class T> struct X {
  typedef X<T> Same;
  Same *q;
  int f() const { return q ? 1 : 42; }
};
