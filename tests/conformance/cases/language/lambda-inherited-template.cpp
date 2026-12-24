/* cf-test
purpose = "A member template call can require the enclosing instance before its first specialization."
clauses = ["expr.prim.lambda.capture", "class.member.lookup", "temp.inst"]
mode = "run"
result = 42
*/
struct B {
  template <class T> int f(T n) { return n + 1; }
};
struct D : B {
  int run() {
    return [&] { return f<int>(41); }();
  }
};
int main() {
  D d;
  return d.run();
}
