/* cf-test
purpose = "Omitted array elements of member pointer type are null, including in constant initialization."
clauses = ["dcl.init.aggr", "dcl.init", "conv.mem", "expr.const"]
mode = "run"
result = 42
*/
struct S { int x, y; };
using P = int S::*;
constexpr P fixed[4] = {&S::x, &S::y};
static_assert(fixed[0] && fixed[2] == nullptr && !fixed[3]);
int main() {
  P local[5] = {&S::x, &S::y, nullptr};
  S s{40, 2};
  if (local[2] || local[3] || local[4] || local[0] != fixed[0])
    return 1;
  return s.*local[0] + s.*local[1];
}
