/* cf-test
purpose = "An inner capture by value observes the copied enclosing object."
clauses = ["expr.prim.lambda.capture", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Base {
  int answer() const { return 42; }
};
struct D : Base {
  int run() {
    return [*this] { return [=] { return answer(); }(); }();
  }
};
int main() {
  D d;
  return d.run();
}
