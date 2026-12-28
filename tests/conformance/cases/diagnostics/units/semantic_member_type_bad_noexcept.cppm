export module semantic_member_type_bad_noexcept;
export template<class T> struct X {
  using Q = T;
  Q f() noexcept(sizeof(Q) == 4) { return 42; }
};
