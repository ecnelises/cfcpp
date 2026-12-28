export module semantic_member_type_path;
export struct Base {
  using type = int;
};
export template<class T> struct X {
  using Q = T;
  using R = typename Q::type;
  int f() { return sizeof(R) + 38; }
};
