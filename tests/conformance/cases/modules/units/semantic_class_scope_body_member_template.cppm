export module semantic_class_scope_body_member_template;
export template<class T> struct X {
  using P = T;
  using S = X<T>;
  static constexpr int V = 42;
  template<class Z> int f(Z z) const { return sizeof(typename S::P) + z; }
};
