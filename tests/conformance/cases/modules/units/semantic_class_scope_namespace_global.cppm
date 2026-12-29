export module semantic_class_scope_namespace_global;
export namespace N {
template<class T> struct X {
  using P = T;
  int f() const { return sizeof(::N::X<T>::P) + 38; }
};
} // namespace N
