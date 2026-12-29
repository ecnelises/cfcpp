export module semantic_class_binding_hide_member;
export template<class T> struct X {
  static constexpr long long x = 5;
  int f(T x, int k = sizeof(x)) { return k + 38; }
};
