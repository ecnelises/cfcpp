/* cf-test
purpose = "Use depth-first left-to-right order independently of initializer spelling."
clauses = ["class.mi","class.base.init"]
mode = "run"
result = 42
*/
int trace = 0;
struct A {
  A() { trace = trace * 10 + 1; }
};
struct B {
  B() { trace = trace * 10 + 2; }
};
struct L : virtual A, virtual B {
  L() { trace = trace * 10 + 3; }
};
struct R : virtual B, virtual A {
  R() { trace = trace * 10 + 4; }
};
struct D : L, R {
  D() : B(), A() {}
};
int main() {
  D d;
  return trace == 1234 ? 42 : 1;
}
