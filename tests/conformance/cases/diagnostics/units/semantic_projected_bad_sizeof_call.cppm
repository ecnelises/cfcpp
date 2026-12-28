export module semantic_projected_bad_sizeof_call;
export template<int V>
concept Count = V > 0;
export template<int N> struct X {
  static constexpr int V = []<class U>(U) { return sizeof(U) + 2; }(2);
  int f() const
    requires Count<V>
  {
    return 1;
  }
  int f() const
    requires(Count<6> && true)
  {
    return 42;
  }
};
