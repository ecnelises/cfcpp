template<class T, class... Args> struct X {
  int n = 40 + sizeof...(Args);
  X();
};
extern template struct X<int, char, long>;
template<class T, class... Args> X<T, Args...>::X() = default;
template struct X<int, char, long>;
