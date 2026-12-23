/* cf-test
purpose = "An assignment through a base reference leaves the object links intact."
clauses = ["class.mi","class.copy.assign"]
mode = "run"
result = 42
*/
struct V {
  int n = 9;
};
struct B : virtual V {
  int m = 0;
};
struct D : B {
  int p = 5;
};
int main() {
  D x;
  B src;
  src.n = 42;
  B &target = x;
  target = src;
  src.n = 1;
  return x.p == 5 ? x.n : 2;
}
