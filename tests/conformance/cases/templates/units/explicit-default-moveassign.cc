template<class T> struct X {
  int n = 0;
  X &operator=(X &&);
};
extern template struct X<int>;
template<class T> X<T> &X<T>::operator=(X &&) = default;
template struct X<int>;
