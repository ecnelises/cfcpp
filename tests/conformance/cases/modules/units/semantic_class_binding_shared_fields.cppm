export module semantic_class_binding_shared_fields;
export template<class T> struct X {
  static constexpr auto n = sizeof(T), m = n + 1;
  T a[n], b[X::m];
};
