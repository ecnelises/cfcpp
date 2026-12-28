export module semantic_member_type_width;
export template<class T> struct X {
  using Q = T;
  unsigned n : sizeof(Q);
};
