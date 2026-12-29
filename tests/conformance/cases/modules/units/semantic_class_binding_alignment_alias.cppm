export module semantic_class_binding_alignment_alias;
export template<class T> struct X {
  using S = X;
  static constexpr int ok = 8;
  alignas(S::ok) int a;
};
