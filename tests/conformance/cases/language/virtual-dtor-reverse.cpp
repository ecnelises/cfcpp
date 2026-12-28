/* cf-test
purpose = "After the complete destructor body destroy two virtual bases in reverse construction order."
clauses = ["class.dtor", "class.mi", "basic.link"]
units = ["units/virtual_dtor_reverse.cc"]
mode = "run"
result = 42
*/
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
int trace;
A::~A() { trace = trace * 10 + 2; }
B::~B() { trace = trace * 10 + 3; }
int main() {
  {
    C c;
  }
  return trace == 123 ? 42 : 1;
}
