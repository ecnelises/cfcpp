export module semantic_class_scope_default_pointer;
export template<class T> struct X {
  template<class U = X *> static int f() {
    return sizeof(U) == sizeof(void *) ? 42 : 1;
  }
};
