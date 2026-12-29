export module semantic_class_binding_global_current;
export template<class T> struct X {
  using S = X;
  int f(int i = ::X<T>::ok) const { return i; }
  static constexpr int ok = 42;
};
