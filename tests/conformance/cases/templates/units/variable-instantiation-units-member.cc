struct X {
  template<class T> static inline T v = 10;
};
int *address() { return &X::v<int>; }
