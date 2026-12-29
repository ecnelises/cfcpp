export module semantic_class_binding_member_bound;
export template<class T> struct X {
  static constexpr int n = sizeof(T);
  T a[n];
};
