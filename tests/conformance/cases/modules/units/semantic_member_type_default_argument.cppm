export module semantic_member_type_default_argument;
export template<class T> struct X {
  using Q = T;
  int f(Q x = sizeof(Q)) { return x + 38; }
};
