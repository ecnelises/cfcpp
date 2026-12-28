export module semantic_member_type_size;
export template<class T> struct X {
  using Q = T;
  int f() { return sizeof(Q) + 38; }
};
