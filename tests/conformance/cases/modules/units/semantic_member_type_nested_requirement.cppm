export module semantic_member_type_nested_requirement;
export template<class T> struct X {
  using Q = T;
  int f()
    requires(requires { requires sizeof(Q) == 4; })
  {
    return 42;
  }
};
