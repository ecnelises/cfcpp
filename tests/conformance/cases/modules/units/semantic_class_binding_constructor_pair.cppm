export module semantic_class_binding_constructor_pair;
export template<class T> struct X {
  T v;
  X(T a, int k = 7, int l = sizeof(k) + 38) : v(l) {}
};
