export module semantic_class_scope_pointer_array;
export template<class T> struct X {
  using S = X;
  S *a[3];
  int f() const { return sizeof(a) / sizeof(X *) + 39; }
};
