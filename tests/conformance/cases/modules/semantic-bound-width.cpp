/* cf-test
purpose = "Bind the type of a namespace constant in a non-type parameter before writing the declaration image."
clauses = ["module.import", "temp.param", "dcl.type.decltype", "temp.type"]
units = ["units/semantic_bound_width.cppm"]
mode = "run"
result = 42
*/
import semantic_bound_width;
int main() {
  Count<> value{};
  Count<21u> *p = &value;
  return sizeof(*p);
}
