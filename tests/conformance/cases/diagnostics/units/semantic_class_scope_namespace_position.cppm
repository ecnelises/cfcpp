export module semantic_class_scope_namespace_position;
export template<class V> struct Tag {};
export template<class U>
concept A = sizeof(Tag<U>) > 0;
export namespace N {
template<class T, class U> struct X {
  using P = T;
  int f() const
    requires A<typename ::N::X<T, U>::P>
  {
    return 1;
  }
  int f() const
    requires(A<U> && true)
  {
    return 42;
  }
};
} // namespace N
