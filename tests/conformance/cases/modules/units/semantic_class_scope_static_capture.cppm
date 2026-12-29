export module semantic_class_scope_static_capture;
export template<int V>
concept Count = V > 0;
export template<int N> struct X {
  static constexpr auto op = [base = N]<class U>(U x) { return U(base) + x; };
  static constexpr int V = op(2);
  int f() const
    requires Count<V>
  {
    return 1;
  }
  int f() const
    requires(Count<X::V> && true)
  {
    return 42;
  }
};
