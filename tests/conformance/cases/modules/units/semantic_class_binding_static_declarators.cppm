export module semantic_class_binding_static_declarators;
export template<class T> struct X {
  static constexpr int n = sizeof(T), m = X::n + 1, k = X<T>::m + 1;
  T a[k];
};
