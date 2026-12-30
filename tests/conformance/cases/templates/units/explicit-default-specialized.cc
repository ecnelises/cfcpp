template<class T> struct X {
  int n = 42;
  X();
};
template<> X<int>::X() : n(42) {}
template struct X<int>;
