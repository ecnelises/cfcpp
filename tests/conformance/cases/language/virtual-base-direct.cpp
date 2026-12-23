/* cf-test
purpose = "A direct virtual base accepts an explicit mem-initializer."
clauses = ["class.mi","class.base.init"]
mode = "run"
result = 42
*/
struct V {
  int n;
  V(int x) : n(x) {}
};
struct A : virtual V {
  A() : V(42) {}
};
int main() {
  A a;
  return a.n;
}
