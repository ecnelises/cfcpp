export module semantic_class_scope_other_fixed;
export template<class T> struct X {
  using P = T;
  int f() const { return sizeof(typename X<int>::P) + 38; }
};
