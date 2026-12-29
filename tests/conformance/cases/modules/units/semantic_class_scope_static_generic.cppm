export module semantic_class_scope_static_generic;
export template<int V>
concept Count = V > 0;
export template<int N> struct X {
  static constexpr auto op = []<class T, class U>(T x, U y) {
    return U(x) + y;
  };
  static constexpr int V = op(4, 2);
  int f() const
    requires Count<V>
  {
    return 1;
  }
  int f() const
    requires(Count<X<N>::V> && true)
  {
    return 42;
  }
};
