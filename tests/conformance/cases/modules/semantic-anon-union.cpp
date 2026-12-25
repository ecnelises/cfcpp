/* cf-test
purpose = "Round-trip anonymous union members inside structs through semantic module interfaces."
clauses = ["module.interface", "class.union.anon"]
mode = "run"
result = 42
units = ["units/semantic_anon_union.cppm"]
*/
import semantic_anon_union;

constexpr int check_constexpr() {
  Tagged t{1, 20};
  return t.i;
}

static_assert(check_constexpr() == 20);

int main() {
  Tagged t{};
  t.tag = 1;
  t.i = 20;
  int first = read_tagged(t);
  t.tag = 2;
  t.d = 22.0;
  int second = read_tagged(t);
  return first + second;
}
