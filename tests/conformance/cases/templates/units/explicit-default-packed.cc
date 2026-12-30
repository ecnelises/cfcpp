template<class T, class... Args> struct X {
  int n = 42;
  X();
};
extern template struct X<int>;
template<class T, class... Args> X<T, Args...>::X() = default;
template struct X<int>;
