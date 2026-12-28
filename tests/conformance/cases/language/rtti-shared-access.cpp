/* cf-test
purpose = "Merge distinct access paths to one shared base and count all derived candidates before testing public accessibility."
clauses = ["expr.dynamic.cast", "class.mi", "class.access.base"]
mode = "run"
result = 42
*/
struct Root { virtual int tag() const { return 1; } };
struct Item : virtual Root {};
struct First : Item {};
struct Second : Item {};
struct Pair : First, Second {};
struct Hidden : private First, Second {};
struct Half : private First, virtual Root {};
int test(Root *v) {
  if (dynamic_cast<Item *>(v)) return 1;
  auto p = dynamic_cast<Pair *>(v);
  if (!p || dynamic_cast<Second *>(v) != static_cast<Second *>(p)) return 2;
  return 19;
}
int main() {
  Pair p;
  Half h;
  Hidden d;
  Root *r = &h, *both = &d;
  if (dynamic_cast<Item *>(both)) return 3;
  if (!dynamic_cast<Hidden *>(both) || !dynamic_cast<Half *>(r)) return 4;
  if (!dynamic_cast<Item *>(r) || !dynamic_cast<First *>(r)) return 5;
  return test(&p) + 23;
}
