template<class T> struct X {
  int n = 42;
  X() noexcept;
};
extern template struct X<int>;
template<class T> X<T>::X() noexcept = default;
template struct X<int>;
