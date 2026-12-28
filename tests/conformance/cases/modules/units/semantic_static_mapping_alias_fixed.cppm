export module semantic_static_mapping_alias_fixed;

export template<int V>
concept Count = (V > 0);

export template<class T> struct X {
  using P = int;
  static constexpr int Q = sizeof(T);
  static constexpr int R = sizeof(P);
  int f() const
    requires Count<R>
  {
    return 1;
  }
  int f() const
    requires(Count<4> && true)
  {
    return 42;
  }
};
