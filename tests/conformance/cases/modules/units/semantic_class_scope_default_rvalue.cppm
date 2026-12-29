export module semantic_class_scope_default_rvalue;
export template<class T> struct X {
  int n;
  template<class U = X &&> static int f() { return sizeof(U) + 38; }
};
