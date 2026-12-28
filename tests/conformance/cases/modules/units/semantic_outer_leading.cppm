export module semantic_outer_leading;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept Via = A<T>;
export template<class T> struct X {
  template<class V>
    requires A<T>
  int f(V v) const {
    return 1;
  }
  template<class V>
    requires(Via<T> && true)
  int f(V v) const {
    return 42;
  }
};
