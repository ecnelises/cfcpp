/* cf-test
purpose = "A derived class with an anonymous union still supports base member pointer conversions and inverse casts."
clauses = ["conv.mem", "expr.static.cast", "expr.mptr.oper", "class.union.anon"]
mode = "run"
result = 42
*/
struct A { int x; };
struct B { int y; };
struct C : A, B {
  union { int z; double d; };
};
using P = int B::*;
using D = int C::*;
D up(P p) { return p; }
P back(D p) { return static_cast<P>(p); }
int main() {
  C c{};
  c.y = 40;
  c.z = 2;
  if (up(nullptr) || back(nullptr) || back(up(&B::y)) != &B::y)
    return 1;
  D last = &C::z;
  return c.*up(&B::y) + c.*last;
}
