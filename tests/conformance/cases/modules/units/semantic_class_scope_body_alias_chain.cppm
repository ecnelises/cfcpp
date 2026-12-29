export module semantic_class_scope_body_alias_chain;
export template<class T> struct X {
  using P = T;
  using S = X;
  using Y = S;
  static constexpr int V = 42;
  template<class Z> int f(Z z) const {
    return sizeof(typename X<T>::S::Y::P) + z;
  }
};
