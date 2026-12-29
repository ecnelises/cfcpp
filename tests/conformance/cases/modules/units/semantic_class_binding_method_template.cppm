export module semantic_class_binding_method_template;
export template<class T> struct X {
  template<class U> int f(U x, int k = sizeof(x)) { return k + 38; }
};
