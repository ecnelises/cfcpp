struct B {
  int value;
  B(int) : value(20) {}
  B(long) : value(22) {}
};
template<class T> struct D { B b = T{}; };
int peer() { D<int> d; return d.b.value; }
