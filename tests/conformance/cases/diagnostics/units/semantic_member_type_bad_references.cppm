export module semantic_member_type_bad_references;
export template<class T> struct X {
  using Q = T &;
  Q a, b;
};
