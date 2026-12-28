export module semantic_member_type_requirement_parameter;
export template<class T> struct X {
  using Q = long long;
  int f()
    requires(requires(int Q) { requires sizeof(Q) == 4; })
  {
    return 42;
  }
};
