export module semantic_class_binding_interleaved;
export template<class T> struct X {
  using I = T;
  static constexpr auto n = sizeof(I);
  using A = I[n];
  static constexpr auto m = sizeof(A);
  using B = I[m];
  B b;
};
