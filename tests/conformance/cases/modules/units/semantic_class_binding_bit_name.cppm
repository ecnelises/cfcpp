export module semantic_class_binding_bit_name;
export template<class T> struct X {
  using S = X;
  static constexpr int ok = 7;
  unsigned a : ok;
};
