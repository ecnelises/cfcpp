export module semantic_class_binding_member_type;
export template<class T> struct X {
  static constexpr int count = sizeof(T);
  using A = T[count];
  int f() const { return sizeof(A); }
};
