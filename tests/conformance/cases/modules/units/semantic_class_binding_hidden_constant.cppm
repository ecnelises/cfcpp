export module semantic_class_binding_hidden_constant;
inline constexpr int n = 45;
export template<class T> struct X {
  static constexpr int n = sizeof(T);
  int a[n];
};
