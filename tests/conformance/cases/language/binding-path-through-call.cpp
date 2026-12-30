/* cf-test
purpose = "Do not extend a temporary through a function that returns its reference parameter."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int live;
struct A {
  int a, b;
  A(int v) : a(v), b(v + 1) { ++live; }
  ~A() { --live; }
};
const int &id(const int &v) { return v; }
bool choose() { return true; }
int main() {
  static const int &r = choose() ? id(A(1).a) : id(A(3).b);
  return live == 0 ? 42 : 3;
}
