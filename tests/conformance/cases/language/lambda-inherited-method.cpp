/* cf-test
purpose = "Call a base member on the object captured by this."
clauses = ["expr.prim.lambda.capture", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Base {
  int f() { return 42; }
};
struct Derived : Base {
  int call() {
    return [this] { return f(); }();
  }
};
int main() {
  Derived d;
  return d.call();
}
