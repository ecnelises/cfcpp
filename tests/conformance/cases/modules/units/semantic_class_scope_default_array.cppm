export module semantic_class_scope_default_array;
export template<class T> struct X {
  using S = X;
  static constexpr int K = 38 + sizeof(T);
  template<class U = int[::X<T>::K]> static int f() {
    return sizeof(U) / sizeof(int);
  }
};
