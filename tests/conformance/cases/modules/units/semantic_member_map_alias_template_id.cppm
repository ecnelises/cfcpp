export module semantic_member_map_alias_template_id;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct Box {};
export template<class T> struct X {
  using Q = Box<T>;
  int f(int v) const
    requires A<Box<T>>
  {
    return 1;
  }
  int f(int v) const
    requires(A<Q> && true)
  {
    return 42;
  }
};
