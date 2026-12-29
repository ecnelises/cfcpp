export module semantic_class_scope_default_fixed;
export template<class T> struct X {
  T n;
  template<class U = X<int>> static int f() { return sizeof(U) + 38; }
};
