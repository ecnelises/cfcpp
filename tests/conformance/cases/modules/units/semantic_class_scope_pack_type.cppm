export module semantic_class_scope_pack_type;
export template<class... T> struct X {
  using P = int;
  int f() const { return sizeof(typename X<T...>::P) + 38; }
};
