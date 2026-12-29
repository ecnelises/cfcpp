export module semantic_class_scope_other_forward;
export template<class U> struct X;
export template<class T> struct X {
  using Other = X<int>;
  using P = T;
  int f() const { return sizeof(typename Other::P) + 38; }
};
