export module semantic_class_binding_alignment;
export template<class T> struct X {
  static constexpr auto n = sizeof(T) * 2;
  alignas(X::n) char a;
};
