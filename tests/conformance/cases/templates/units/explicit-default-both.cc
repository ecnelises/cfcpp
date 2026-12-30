template<class T> struct X {
  int n = 42;
  X();
};
template<class T> inline X<T>::X() = default;
extern template struct X<int>;
template struct X<int>;
