/* cf-test
purpose = "Preserve static_assert declarations with optional messages in primary and partial semantic class templates."
clauses = ["dcl.pre", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_static_assert.cppm"]
*/
import semantic_static_assert;

static_assert(AlignedBuf<int, 3>{{10, 42, 20}}.get(1) == 42);
static_assert(AlignedBuf<int *, 2>::capacity == 2);

int main() {
  AlignedBuf<int, 3> b{{10, 42, 20}};
  if (AlignedBuf<int *, 4>::capacity != 4)
    return 1;
  return b.get(1);
}
