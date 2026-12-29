export module semantic_class_binding_argument_query;
export template<int N> struct A {
  char v[N];
};
export template<class T> struct X {
  static constexpr int b = sizeof(T) + 2;
  using B = A<b>;
  static constexpr int n = sizeof(B);
};
