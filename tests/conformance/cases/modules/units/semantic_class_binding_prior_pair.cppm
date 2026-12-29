export module semantic_class_binding_prior_pair;
export template<class T> struct X {
  int f(T x, T y, int k = sizeof(x + y)) { return k + 38; }
};
