export module semantic_member_type_bad_query;
export template<class T> struct X {
  using Q = T;
  int f()
    requires(sizeof(Q) == 4)
  {
    return 42;
  }
};
