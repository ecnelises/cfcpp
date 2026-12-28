export module semantic_outer_forward;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept Via = A<T>;
export template<class T, class U> struct X {
  template<class V>
  int f(V v) const
    requires A<T>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Via<T> && true)
  {
    return 42;
  }
};
