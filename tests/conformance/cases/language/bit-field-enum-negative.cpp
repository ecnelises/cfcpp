/* cf-test
purpose = "A two-bit enum with negative enumerators retains its sign."
clauses = ["class.bit","dcl.enum"]
mode = "run"
result = 42
*/
enum Neg { lo = -2, hi = 1 };
struct A {
  Neg b : 2;
  int n : 7;
};
int main() {
  A a{lo, 44};
  return a.b + a.n;
}
