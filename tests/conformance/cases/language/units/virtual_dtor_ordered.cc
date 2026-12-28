extern int s;
struct V {
  ~V();
};
struct A : virtual V {
  ~A();
};
A::~A() { s += 2; }
