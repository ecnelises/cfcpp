export module semantic_class_scope_field_global;
export template<class T> struct X {
  using P = T;
  static constexpr int V = 42;
  typename ::X<T>::P m = ::X<T>::V;
  int f() const { return m; }
};
