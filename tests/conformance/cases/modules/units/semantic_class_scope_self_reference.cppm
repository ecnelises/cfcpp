export module semantic_class_scope_self_reference;
export template<class V> struct Tag {};
export template<class U>
concept A = (sizeof(Tag<U>) > 0);
export template<class T> struct X {
  int f() const
    requires A<const X &>
  {
    return 1;
  }
  int f() const
    requires(A<const X<T> &> && true)
  {
    return 42;
  }
};
