export module semantic_class_scope_alias_typedef;
export template<class T> struct X {
  using P = T;
  static constexpr int V = 42;
  typedef typename X<T>::P Q;
  Q u;
  int f() const { return u; }
};
