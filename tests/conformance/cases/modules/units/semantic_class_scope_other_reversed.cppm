export module semantic_class_scope_other_reversed;
export namespace A {
template<class T, class U> struct X {
  using P = T;
  int f() const { return sizeof(typename A::X<U, T>::P) + 38; }
};
} // namespace A
