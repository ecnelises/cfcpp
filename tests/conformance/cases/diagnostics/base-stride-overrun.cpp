/* cf-test
purpose = "A pointer to an embedded base does not inherit later array elements from the enclosing allocation."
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
  Arm *p = &objects[0];
  return (p + 2) - p; // cf-fail
}
static_assert(probe() == 2);
int main() { return 0; }
