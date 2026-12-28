export module semantic_member_type_alignment;
export template<class T> struct X {
  using Q = T;
  int f() { return alignof(Q) + 38; }
};
