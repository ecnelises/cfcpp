export module semantic_class_binding_method_pack;
export template<class T> struct X {
  template<class... U> int f(U... a, int k = sizeof...(a)) { return k + 40; }
};
