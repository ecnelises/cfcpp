/* cf-test
purpose = "A call to an inherited method can implicitly capture this."
clauses = ["expr.prim.lambda.capture", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Base {
  int f() { return 42; }
};
struct Derived : Base {
  int call() {
    return [&] { return f(); }();
  }
};
int main() {
  Derived d;
  return d.call();
}
