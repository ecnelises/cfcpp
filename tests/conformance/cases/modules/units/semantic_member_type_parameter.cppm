export module semantic_member_type_parameter;
export template<class T> struct X {
  using Q = long long;
  int f(int Q) { return sizeof(Q) + 38; }
};
