/* cf-test
purpose = "Round-trip non-scalar array and nested aggregate runtime default member initializers referencing earlier fields, this, globals, and module functions through semantic module interfaces."
clauses = ["module.interface", "class.mem"]
mode = "run"
result = 42
units = ["units/nonconst_aggregate_init.cppm"]
*/
import nonconst_aggregate_init;
int main() {
  RuntimeAgg a{};
  if (a.arr[0] != 12 || a.arr[1] != 10 || a.arr[2] != 22)
    return 1;
  if (a.p.first != 13 || a.p.second != 20)
    return 2;
  if (a.partial[0] != 10 || a.partial[1] != 12 || a.partial[2] != 0)
    return 3;
  g_val = 20;
  RuntimeAgg b{};
  if (b.arr[0] != 12 || b.arr[1] != 20 || b.arr[2] != 32)
    return 4;
  if (b.p.first != 13 || b.p.second != 40)
    return 5;
  return b.arr[1] + b.arr[2] - 10;
}
