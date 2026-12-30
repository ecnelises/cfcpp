template<class T> struct O {
  struct X {
    int n = 42;
    X();
  };
};
extern template struct O<int>::X;
template<class T> O<T>::X::X() = default;
template struct O<int>::X;
