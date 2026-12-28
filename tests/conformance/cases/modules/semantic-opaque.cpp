/* cf-test
purpose = "An imported alias and an explicit template-id denote the same incomplete specialization after substituting the default."
clauses = ["module.interface", "module.import", "temp.inst"]
units = ["units/semantic_opaque.cppm"]
mode = "run"
result = 42
*/
import semantic_opaque;
static_assert(is_null<int>(nullptr));
int main() {
  Handle p = nullptr;
  Ptr<int> q = p;
  return is_null<int>(q) ? 42 : 1;
}
