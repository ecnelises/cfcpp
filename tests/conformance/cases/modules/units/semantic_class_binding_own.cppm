export module semantic_class_binding_own;
export template<class T> struct X {
  int f(T x = sizeof(x)) { return x + 38; }
};
