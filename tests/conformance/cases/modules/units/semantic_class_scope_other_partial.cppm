export module semantic_class_scope_other_partial;
export template<class T> struct X {
  using P = T;
  int f() const { return sizeof(typename X<T *>::P) + 38; }
};
template<class U> struct X<U *> {
  using P = int;
};
