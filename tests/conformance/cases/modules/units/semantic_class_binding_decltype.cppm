export module semantic_class_binding_decltype;
export template<class T> struct X {
  static constexpr int i = sizeof(T);
  decltype(i) v;
};
