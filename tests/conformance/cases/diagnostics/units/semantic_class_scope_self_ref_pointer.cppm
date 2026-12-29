export module semantic_class_scope_self_ref_pointer;
export template<class V> struct Tag {};
export template<class U>
concept A = sizeof(Tag<U>) > 0;
export template<class T, class U> struct X {
  int f() const
    requires A<Tag<const X &>>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<const X<T, U> *>> && true)
  {
    return 42;
  }
};
