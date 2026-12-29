export module semantic_class_binding_shared_typedef;
export template<class T> struct X {
  static constexpr auto n = sizeof(T);
  typedef T A[n], B[2 * n];
  A a;
  B b;
};
