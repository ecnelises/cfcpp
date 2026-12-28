/* cf-test
purpose = "A user copy constructor sees the virtual base already copied by the most-derived class."
clauses = ["class.mi", "class.base.init", "class.copy.ctor"]
mode = "run"
result = 42
*/
int effects;
struct Root {
  int v;
  Root(int n) : v(n) {}
  Root(const Root &r) : v(r.v + 1) { ++effects; }
};
struct Arm : virtual Root {
  int sum;
  Arm() : Root(8), sum(v) {}
  Arm(const Arm &r) : Root(r), sum(v + r.v) {}
};
struct Top : Arm {
  long long pad[3]{};
  Top() : Root(12) {}
};
int main() {
  Arm a;
  Arm b = a;
  Top t;
  Top u = t;
  if (effects != 2 || b.v != 9 || u.v != 13)
    return 1;
  return b.sum + u.sum;
}
