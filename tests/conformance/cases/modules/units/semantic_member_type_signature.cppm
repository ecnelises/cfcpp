export module semantic_member_type_signature;
export template<class T> struct X {
  using Q = T;
  Q f(Q x) { return x + 2; }
};
