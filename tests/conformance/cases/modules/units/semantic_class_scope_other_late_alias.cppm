export module semantic_class_scope_other_late_alias;
export template<class T> struct X {
  using P = T;
  int f() const { return sizeof(typename X<T>::Q) + 38; }
  using Q = int;
};
