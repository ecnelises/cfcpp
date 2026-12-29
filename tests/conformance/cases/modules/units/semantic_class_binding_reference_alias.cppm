export module semantic_class_binding_reference_alias;
export template<class T> struct X {
  static constexpr int n = sizeof(T);
  using A = T (&)[n];
  int f(A a) { return a[0]; }
};
