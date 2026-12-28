export module semantic_member_type_dependent;
export struct Base {
  using type = int;
};
export template<class T> struct X {
  using Q = typename T::type;
  int f() { return sizeof(Q) + 38; }
};
