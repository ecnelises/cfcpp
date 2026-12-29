export module semantic_class_binding_later_type;
export template<class T> struct X {
  int f(int k = sizeof(P)) { return k + 38; }
  using P = T;
};
