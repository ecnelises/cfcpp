extern int n;
struct V {
  ~V();
};
struct A : virtual V {
  ~A();
};
struct B : virtual V {
  ~B();
};
A::~A() { n += 3; }
B::~B() { n += 9; }
