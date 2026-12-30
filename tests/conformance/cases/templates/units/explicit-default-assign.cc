template<class T> struct X {
  int n;
  X &operator=(const X &);
};
extern template struct X<int>;
template<class T> X<T> &X<T>::operator=(const X &) = default;
template struct X<int>;
