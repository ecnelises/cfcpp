export module semantic_class_binding_prior;
export template<class T> struct X {
  int f(T x, int k = sizeof(x)) { return k + 38; }
};
