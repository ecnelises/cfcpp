/* cf-test
purpose = "An inherited constructor sees the virtual base initialized for the most-derived type."
clauses = ["class.mi", "class.base.init", "class.inhctor.init"]
mode = "run"
result = 42
*/
int n;
struct Root {
  int v = 0;
};
struct Arm : virtual Root {
  int x;
  Arm(int a, int b = 2) : Root{a}, x(v + a + b) { ++n; }
};
struct Derived : Arm {
  long long z = 0;
  using Arm::Arm;
};
struct Top : Derived {
  Top() : Root{29}, Derived(5) {}
};
int main() {
  Derived d(4);
  Top t;
  if (n != 2 || d.v != 0 || t.v != 29)
    return 1;
  return d.x + t.x;
}
