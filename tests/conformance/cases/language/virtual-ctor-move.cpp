/* cf-test
purpose = "Move the shared subobject just once when the base has a user move constructor."
clauses = ["class.mi", "class.base.init", "class.copy.ctor"]
mode = "run"
result = 42
*/
int effects;
struct Root {
  int v;
  Root(int n) : v(n) {}
  Root(Root &&r) : v(r.v + 2) { ++effects; }
};
struct Arm : virtual Root {
  int sum = 0;
  Arm() : Root(8) {}
  Arm(Arm &&r) : Root(static_cast<Root &&>(r)), sum(v + r.v) {}
};
struct Top : Arm {
  long long pad[3]{};
  Top() : Root(11) {}
};
int main() {
  Arm a;
  Arm b = static_cast<Arm &&>(a);
  Top t;
  Top u = static_cast<Top &&>(t);
  if (effects != 2 || b.v != 10 || u.v != 13)
    return 1;
  return b.sum + u.sum;
}
