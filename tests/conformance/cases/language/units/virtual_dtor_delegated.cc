extern int visits;
struct V {
  ~V();
};
struct A : virtual V {
  A();
  A(int);
  ~A();
};
A::A() : A(0) { throw 13; }
A::A(int) {}
A::~A() { visits += 9; }
