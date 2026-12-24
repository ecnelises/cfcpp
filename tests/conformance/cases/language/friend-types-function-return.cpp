/* cf-test
purpose = "Preserve a cv-qualified return type on a friend function."
clauses = ["class.friend", "basic.lookup.argdep"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
class A {
  int n = 42;
  friend const int &get(const A &a) { return a.n; }
};
int main() {
  A a;
  return get(a);
}
