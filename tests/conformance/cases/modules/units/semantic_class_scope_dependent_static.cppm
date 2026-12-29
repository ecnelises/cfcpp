export module semantic_class_scope_dependent_static;
export struct A {
  static constexpr int v = 42;
};
export template<class T> struct X {
  using P = T;
  int f() const { return X<T>::P::v; }
};
