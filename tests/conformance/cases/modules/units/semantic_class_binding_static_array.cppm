export module semantic_class_binding_static_array;
export template<class T> struct X {
  static constexpr int n = sizeof(T);
  static constexpr T a[n] = {};
};
