export module semantic_static_mapping_bad_query;

export template<int V>
concept Count = (V > 0);

export template<class T> struct X {
  using P = T;
  static constexpr int Q = sizeof(T);
  static constexpr int R = sizeof(P);
  int f() const
    requires Count<Q>
  {
    return 1;
  }
  int f() const
    requires(Count<sizeof(T)> && true)
  {
    return 42;
  }
};
