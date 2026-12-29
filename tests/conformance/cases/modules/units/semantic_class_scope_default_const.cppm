export module semantic_class_scope_default_const;
export template<class T> struct X {
  int n;
  template<class U = const X> static int f() { return sizeof(U) + 38; }
};
