/* cf-test
purpose = "Permit a friend to call a reintroduced protected function."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class Base {
protected:
  static int f(int n) { return n + 1; }
};
struct Top;
struct Visitor {
  static int run();
};
class Top : private Base {
  friend struct Visitor;
  using Base::f;
  static int f(void *) { return 1; }
};
int Visitor::run() { return Top::f(41); }
int main() { return Visitor::run(); }
