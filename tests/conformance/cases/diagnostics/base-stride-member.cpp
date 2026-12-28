/* cf-test
purpose = "Projecting a field discards the enclosing base's stride even when the field begins the base."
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
  Outer objects[5]{};
  Arm *arm = &objects[0];
  int *p = &arm->own;
  return (p + sizeof(Arm) / sizeof(int)) - p; // cf-fail
}
constexpr int invalid = probe();
int main() { return 0; }
