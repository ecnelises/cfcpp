/* cf-test
purpose = "Import a fixed decltype constant parameter used by a defaulted alias and an array bound."
clauses = ["module.import", "temp.param", "dcl.type.decltype", "temp.type"]
units = ["units/semantic_bound_size.cppm"]
mode = "run"
result = 42
*/
import semantic_bound_size;
static_assert(sizeof(Double<3>) == 6);
int main() {
  Double<> value{};
  Store<6 * 7> *p = &value;
  return sizeof(*p);
}
