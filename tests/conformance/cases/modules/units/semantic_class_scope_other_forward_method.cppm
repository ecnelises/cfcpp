export module semantic_class_scope_other_forward_method;
export template<class U> struct X;
export template<class T> struct X {
  using P = T;
  template<class U> int f(U x) const { return sizeof(typename X<U>::P) + x; }
};
