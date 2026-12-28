export module semantic_static_mapping_namespace_member;
export template<int V>
concept Count = (V > 0);
export namespace Other {
inline constexpr int Q = 4;
}
export template<int N> struct X {
  static constexpr int Q = N;
  int f() const
    requires Count<Q>
  {
    return 1;
  }
  int f() const
    requires(Count<Other::Q> && true)
  {
    return 42;
  }
};
