export module semantic_class_scope_hidden_type;
export template<class T> struct X {
  using P = T;
  int f(int P) const { return sizeof(typename X::P) + P; }
};
