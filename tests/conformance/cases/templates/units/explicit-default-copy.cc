template<class T> struct X {
  int n = 42;
  X() = default;
  X(const X &);
};
extern template struct X<int>;
template<class T> X<T>::X(const X &) = default;
template struct X<int>;
