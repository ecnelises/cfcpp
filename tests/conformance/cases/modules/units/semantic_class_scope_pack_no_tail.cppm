export module semantic_class_scope_pack_no_tail;
export template<class T, class... U> struct X {
  using P = T;
  int f() const { return sizeof(typename X<T, U...>::P) + 38; }
};
