export module semantic_class_binding_private_default;
export template<class T> struct X {
  int f(int k = X<T>::seed) { return k; }

private:
  static constexpr int seed = 42;
};
