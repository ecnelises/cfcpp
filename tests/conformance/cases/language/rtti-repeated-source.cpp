/* cf-test
purpose = "Use the physical source for public downcasts even when the target is repeated or lies behind a private edge of a larger object."
clauses = ["expr.dynamic.cast", "class.mi", "class.access.base", "expr.const"]
mode = "run"
result = 42
*/
struct Root { virtual constexpr int tag() const { return 1; } };
struct Branch : Root { int value; constexpr Branch(int n) : value(n) {} };
struct Left : Branch { constexpr Left() : Branch(19) {} };
struct Right : Branch { constexpr Right() : Branch(23) {} };
struct Observer { virtual constexpr int other() const { return 3; } };
struct Pair : Left, Observer, Right {};
struct Hidden : private Left, Observer {
  constexpr Root *get() { return this; }
};
constexpr int check(Pair &p) {
  Root *left = static_cast<Left *>(&p), *right = static_cast<Right *>(&p);
  Observer *s = &p;
  if (dynamic_cast<Branch *>(s) || dynamic_cast<Root *>(s)) return 1;
  auto a = dynamic_cast<Branch *>(left);
  auto b = dynamic_cast<Branch *>(right);
  if (!a || !b || a == b) return 2;
  if (dynamic_cast<Right *>(left) != right || dynamic_cast<Left *>(right) != left) return 3;
  if (dynamic_cast<Pair *>(right) != &p || dynamic_cast<Observer *>(right) != s) return 4;
  Hidden h;
  Root *r = h.get();
  if (dynamic_cast<Hidden *>(r) || dynamic_cast<Observer *>(r)) return 5;
  auto accessible = dynamic_cast<Branch *>(r);
  if (!accessible || accessible->value != 19) return 6;
  return a->value + b->value;
}
constexpr int run() {
  Pair p;
  return check(p);
}
static_assert(run() == 42);
int main() { return run(); }
