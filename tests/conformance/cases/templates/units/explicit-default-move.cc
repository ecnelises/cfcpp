template<class T> struct X {
  int n = 42;
  X() = default;
  X(X &&);
};
extern template struct X<int>;
template<class T> X<T>::X(X &&) = default;
template struct X<int>;
