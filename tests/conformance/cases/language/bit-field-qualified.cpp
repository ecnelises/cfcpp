/* cf-test
purpose = "Class qualification distinguishes hidden base and derived bit-fields."
clauses = ["class.bit","basic.lookup.qual"]
mode = "run"
result = 42
*/
struct A {
  int n : 7;
};
struct B : A {
  int n : 7;
  int read() { return A::n + B::n; }
};
int main() {
  B b{{40}, 2};
  return b.read();
}
