export module semantic_class_binding_global_call;
export template<class T> struct X {
  int f(int k = ::X<T>::seed()) { return k; }
  static int seed() { return 42; }
};
