extern int trace;
struct A {
  ~A();
};
struct B {
  ~B();
};
struct C : virtual B, virtual A {
  ~C();
};
C::~C() { trace = 1; }
