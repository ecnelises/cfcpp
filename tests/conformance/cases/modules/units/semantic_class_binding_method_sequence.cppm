export module semantic_class_binding_method_sequence;
export template<class T> struct X {
  template<class U> static int f(U x, int y = sizeof(x), int z = sizeof(y)) {
    return y + z + 37;
  }
};
