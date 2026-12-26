/* cf-test
purpose = "Semantic template bodies support range-based for loops over arrays and class types with begin()/end(), including mutable/const references, break, and continue."
clauses = ["module.interface", "stmt.ranged", "dcl.constexpr"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_range_for.cppm"]
*/
import semantic_range_for;

constexpr int check_all() {
  FixedSpan<int, 4> fs{{1, 2, 3, 100}};
  fs.add_all(2); // {3, 4, 5, 102}
  int a = fs.sum_filtered(4, 102); // 3 + 5 = 8
  FixedSpan<int, 3> fs2{{10, 12, 12}};
  int b = sum_range(fs2); // 34
  return a + b;           // 8 + 34 = 42
}

static_assert(check_all() == 42);

int main() { return check_all(); }
