struct A {
  int n;
  A() : n(42) {}
};
template<class T> struct X : A {
  X();
};
extern template struct X<int>;
template<class T> X<T>::X() = default;
template struct X<int>;
