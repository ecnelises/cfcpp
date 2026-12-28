export module semantic_member_type_pointer_list;
export template<class T> struct X {
  using Q = T *;
  Q *a, b;
};
