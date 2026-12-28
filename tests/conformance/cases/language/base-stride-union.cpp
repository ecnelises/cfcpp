/* cf-test
purpose = "Use base pointer arithmetic inside a union array and retain the active member when returning from the end."
clauses = ["expr.add", "class.mi", "expr.const"]
years = [26]
mode = "run"
result = 42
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
union Store {
  Outer values[2];
  int other;
};
constexpr int test() {
  Store storage{.values = {}};
  Arm *p = &storage.values[1];
  Arm *end = p + 1;
  if (end - p != 1)
    return 1;
  (end - 1)->shared += p->own;
  return storage.values[1].shared;
}
static_assert(test() == 42);
int main() { return test(); }
