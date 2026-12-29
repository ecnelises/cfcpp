export module semantic_class_binding_array_alias;
export template<class T> struct X {
  static constexpr auto n = sizeof(T);
  using A = T[X::n];
  A a;
};
