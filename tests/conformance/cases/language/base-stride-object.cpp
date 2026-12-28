/* cf-test
purpose = "Preserve matching base and one-past relocations inside a constant aggregate."
clauses = ["expr.add", "expr.const", "dcl.init.aggr"]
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
struct Box {
  const Arm *a;
  const Arm *b;
};
constexpr Box box = [] {
  const Arm *p = &objects[1];
  return Box{p, p + 1};
}();
static_assert(box.b - box.a == 1);
int main() { return (box.b - 1)->own + box.a->shared; }
