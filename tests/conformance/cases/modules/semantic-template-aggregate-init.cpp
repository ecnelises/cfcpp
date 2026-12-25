/* cf-test
purpose = "Round-trip braced array and nested aggregate default member initializers in aggregate class templates through semantic module interfaces."
clauses = ["module.interface", "class.mem"]
mode = "run"
result = 42
units = ["units/template_aggregate_init.cppm"]
*/
import template_aggregate_init;

int main() {
  Pack<> p{};
  if (p.arr[0] != 6 || p.arr[1] != 8 || p.arr[2] != 10)
    return 1;
  if (p.direct[0] != 7 || p.direct[1] != 4)
    return 2;
  if (p.nested.first != 6 || p.nested.second != 10)
    return 3;
  if (p.zeroed.first != 0 || p.zeroed.second != 0)
    return 4;
  base_offset = 10;
  Pack<5> q{};
  if (q.arr[0] != 5 || q.arr[1] != 7 || q.arr[2] != 15)
    return 5;
  if (q.direct[0] != 6 || q.direct[1] != 10)
    return 6;
  if (q.nested.first != 5 || q.nested.second != 15)
    return 7;
  return q.arr[0] + q.arr[1] + q.arr[2] + q.nested.second;
}
