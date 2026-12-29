export module semantic_class_scope_default_self;
export template<class T> struct X {
  template<class U = X> static int f() { return sizeof(U) + 41; }
};
