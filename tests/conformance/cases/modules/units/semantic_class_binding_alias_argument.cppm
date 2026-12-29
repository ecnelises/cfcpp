export module semantic_class_binding_alias_argument;
export template<int N> struct A {
  char v[N];
};
export template<class T> struct X {
  static constexpr int n = sizeof(T);
  using B = A<X::n>;
  B a;
};
