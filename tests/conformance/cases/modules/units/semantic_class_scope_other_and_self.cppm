export module semantic_class_scope_other_and_self;
export template<class T> struct X {
  using P = T;
  template<class U> int f() const {
    return sizeof(typename X<U>::P) + sizeof(typename X<T>::P) + 37;
  }
};
