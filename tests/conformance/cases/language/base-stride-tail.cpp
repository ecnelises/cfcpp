/* cf-test
purpose = "Form the one-past pointer for a virtual arm at the end of the allocation, then return to that arm."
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
constexpr int inspect(Arm *p) {
  Arm *end = p;
  ++end;
  if (end - p != 1 || p - end != -1 || p + 1 != end)
    return 1;
  end -= 1;
  if (end != p)
    return 2;
  return end->own + end->shared;
}
constexpr int test() {
  Outer objects[2]{};
  return inspect(&objects[1]);
}
static_assert(test() == 42);
int main() { return test(); }
