export module semantic_class_scope_body_equivalent;
export template<class T> struct X {
  using P = T;
  static constexpr int V = 42;
  template<class Z> int f(Z z) const { return sizeof(typename X<P>::P) + z; }
};
