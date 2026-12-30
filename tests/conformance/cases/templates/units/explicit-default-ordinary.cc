template<class T> struct X {
  int n = 42;
  X();
};
extern template struct X<int>;
template<class T> X<T>::X() : n(42) {}
template struct X<int>;
