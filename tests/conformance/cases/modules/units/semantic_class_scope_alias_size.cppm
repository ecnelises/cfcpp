export module semantic_class_scope_alias_size;
export template<class T> struct X {
  using S = X;
  int m;
  int f() const { return sizeof(S) + 38; }
};
