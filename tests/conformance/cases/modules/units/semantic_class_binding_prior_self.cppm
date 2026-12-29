export module semantic_class_binding_prior_self;
export template<class T> struct X {
  using S = X;
  int f(int i = S::ok) const { return i; }
  static constexpr int ok = 42;
};
