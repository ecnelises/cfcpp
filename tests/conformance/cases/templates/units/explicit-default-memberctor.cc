template<class T> struct X {
  int n = 42;
  X();
};
extern template X<int>::X();
template<class T> X<T>::X() = default;
template X<int>::X();
