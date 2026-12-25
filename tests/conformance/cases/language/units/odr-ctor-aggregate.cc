struct B {
  int value;
  B(int) : value(20) {}
  B(long) : value(22) {}
};
struct D { B b; };
int peer() { D d{1}; return d.b.value; }
