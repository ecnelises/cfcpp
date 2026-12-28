export module semantic_member_type_requirement;
export template<class T> struct X {
  using Q = T;
  int f()
    requires(requires(Q q) { q + 1; })
  {
    return 42;
  }
};
