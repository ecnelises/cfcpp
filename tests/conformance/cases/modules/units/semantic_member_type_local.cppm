export module semantic_member_type_local;
export template<class T> struct X {
  using Q = T;
  int f() {
    Q x = 21;
    return x + x;
  }
};
