/* cf-test
purpose = "An inherited mutating method in a mutable star-this closure modifies its private copy."
clauses = ["expr.prim.lambda.capture", "class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  int x;
  int f(int d) { return x += d; }
};
struct D : B {
  int run() {
    return [*this]() mutable { return f(2); }();
  }
};
int main() {
  D d{{40}};
  return d.run() == 42 && d.x == 40 ? 42 : 1;
}
