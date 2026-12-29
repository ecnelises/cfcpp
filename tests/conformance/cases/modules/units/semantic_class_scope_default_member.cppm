export module semantic_class_scope_default_member;
export template<class T> struct X {
  using P = T;
  template<class U = typename X::P> static int f() { return sizeof(U) + 38; }
};
