export module semantic_member_type_template_parameter;
export template<class T> struct X {
  using Q = long long;
  template<class Q> int f(Q x) { return sizeof(Q) + 38; }
};
