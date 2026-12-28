extern int trace;
struct V {
  ~V();
};
struct A : virtual V {
  ~A();
};
struct C : virtual A {
  ~C();
};
A::~A() { trace = trace * 10 + 2; }
C::~C() { trace = 1; }
