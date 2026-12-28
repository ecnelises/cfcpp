/* cf-test
purpose = "Retain the storage bound and complete-class stride of a base pointer across constant initializers."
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
constexpr Outer objects[2]{};
constexpr const Arm *first = &objects[1];
constexpr const Arm *last = first + 1;
static_assert(last - first == 1);
static_assert((last - 1)->shared == 19);
constexpr int read(const Arm *a, const Arm *b) {
  if (b - a != 1 || b - 1 != a)
    return 1;
  return a->shared + (b - 1)->own;
}
static_assert(read(first, last) == 42);
int main() { return read(first, last); }
