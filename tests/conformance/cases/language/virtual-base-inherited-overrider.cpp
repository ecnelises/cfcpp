/* cf-test
purpose = "An inherited override remains active when the diamond becomes a base class."
clauses = ["class.mi","class.virtual"]
mode = "run"
result = 42
*/
struct A {
  virtual int f() { return 1; }
};
struct B : virtual A {
  int f() override { return 42; }
};
struct C : virtual A {};
struct D : B, C {};
struct E : D {
  int k[4];
};
int main() {
  E e;
  C *c = &e;
  return c->f();
}
