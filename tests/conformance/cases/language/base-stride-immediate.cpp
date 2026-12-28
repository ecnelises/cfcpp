/* cf-test
purpose = "Keep the origin of a one-past base address returned by an immediate call in both evaluation and runtime code."
clauses = ["expr.add", "expr.const", "dcl.constexpr"]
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
constexpr Outer objects[2]{};
consteval const Arm *tail() {
  const Arm *a = &objects[1];
  return a + 1;
}
constexpr auto pos = tail();
static_assert((pos - 1)->own == 23);
int main() { return (tail() - 1)->own + (pos - 1)->shared; }
