/* cf-test
purpose = "The one-past pointer to a compressed base cannot access a field in neighboring storage."
clauses = ["expr.add", "class.mi", "expr.const"]
years = [26]
mode = "diagnose"
code = "E.constexpr"
*/
struct Root {
  int shared = 19;
};
struct Arm : virtual Root {
  int own = 23;
};
struct Outer : virtual Arm {
  int head = 1;
};
constexpr int probe() {
  Outer objects[3]{};
  Arm *p = &objects[0];
  return (p + 1)->own; // cf-fail
}
constexpr int invalid = probe();
int main() { return 0; }
