export module semantic_class_binding_member_parameter;
export template<class T> struct X {
  static constexpr int n = sizeof(T);
  int f(T (&x)[n]) const { return x[0]; }
};
