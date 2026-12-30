template<class T> struct X {
  int n = 42;
  X();
  T invalid()
    requires(sizeof(T) == 0)
  {
    return T::bad;
  }
};
extern template struct X<int>;
template<class T> X<T>::X() = default;
template struct X<int>;
