export module semantic_class_binding_later_typename;
export template<class T> struct X {
  int f(int k = sizeof(typename X::P)) { return k + 38; }
  using P = T;
};
