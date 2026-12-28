export module semantic_member_type_bad_requirement;
export template<class T> struct X {
  using Q = T;
  int f()
    requires(requires(Q q) { requires sizeof(q) == 4; })
  {
    return 42;
  }
};
