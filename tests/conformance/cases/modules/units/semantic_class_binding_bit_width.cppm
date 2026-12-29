export module semantic_class_binding_bit_width;
export template<class T> struct X {
  static constexpr auto n = sizeof(T) + 3;
  unsigned a : X<T>::n;
};
