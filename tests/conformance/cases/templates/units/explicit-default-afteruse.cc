template<class T> struct X {
  int n = 42;
  X();
};
template<class T> inline X<T>::X() = default;
template struct X<int>;
