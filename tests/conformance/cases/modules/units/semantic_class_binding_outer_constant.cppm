export module semantic_class_binding_outer_constant;
inline constexpr int n = 2;
export template<class T> struct X {
  static constexpr int n = sizeof(T);
  int a[::n];
};
