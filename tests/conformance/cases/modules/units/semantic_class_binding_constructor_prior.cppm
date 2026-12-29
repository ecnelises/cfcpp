export module semantic_class_binding_constructor_prior;
export template<class T> struct X {
  T v;
  X(T x, int k = sizeof(x)) : v(k + 38) {}
};
