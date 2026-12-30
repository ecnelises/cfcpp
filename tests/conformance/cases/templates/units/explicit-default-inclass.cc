template<class T> struct X {
  int n = 42;
  X() = default;
};
extern template struct X<int>;

template struct X<int>;
