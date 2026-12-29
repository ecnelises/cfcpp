export module semantic_class_binding_method_alias;
export template<class T> struct X {
  template<class U> static int f(U x, int k = sizeof(A) + sizeof(x)) {
    return k + 37;
  }
  using A = T;
};
