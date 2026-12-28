export module semantic_member_type_collapse;
export template<class T> struct X {
  typedef T &L;
  using R = L &&;
  R a;
};
