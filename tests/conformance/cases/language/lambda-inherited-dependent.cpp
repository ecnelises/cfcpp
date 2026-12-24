/* cf-test
purpose = "Preserve the captured receiver in a member template instantiation."
clauses = ["expr.prim.lambda.capture", "class.member.lookup", "temp.inst"]
mode = "run"
result = 42
*/
struct Base {
  int f() { return 42; }
};
struct Derived : Base {
  template <class T> int call(T n) {
    return [this] { return f(); }();
  }
};
int main() {
  Derived d;
  return d.call(1);
}
