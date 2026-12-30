/* cf-test
purpose = "Evaluate a temporary receiver returned by value."
clauses = ["expr.ref", "class.temporary"]
mode = "run"
result = 42
*/
struct Base {};
struct A : Base {
  static int f(int x) { return x + 1; }
};
int seen;
A get() {
  ++seen;
  return {};
}
int main() {
  auto cb = get().f;
  return seen == 1 ? cb(41) : 0;
}
