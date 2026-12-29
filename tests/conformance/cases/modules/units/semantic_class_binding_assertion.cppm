export module semantic_class_binding_assertion;
export template<class T> struct X {
  static constexpr auto n = sizeof(T);
  static_assert(X<T>::n == 4);
};
