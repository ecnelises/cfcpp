struct X {
  template<class T> static T v;
};
template<class T> T X::v = 42;
template int X::v<int>;
