export module semantic_class_binding_typedef;
export template<class T> struct X {
  static constexpr auto n = sizeof(T);
  typedef T A[n];
  A a;
};
