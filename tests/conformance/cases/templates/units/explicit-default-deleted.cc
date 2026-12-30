template<class T> struct X {
  int n = 42;
  X();
  X(const X &) = delete;
};
extern template struct X<int>;
template<class T> X<T>::X() = default;
template struct X<int>;
