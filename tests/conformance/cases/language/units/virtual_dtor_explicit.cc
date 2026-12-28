extern int n;
struct V {
  ~V();
};
struct A : virtual V {
  ~A();
};
A::~A() { n += 30; }
