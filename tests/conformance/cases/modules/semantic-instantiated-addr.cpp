/* cf-test
purpose = "Compare the address of a specialization in the interface and importer."
clauses = ["module.interface", "temp.inst", "temp.explicit", "basic.link"]
units = ["units/semantic_instantiated_addr.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_addr;
int main() {
  auto p = pick();
  return p == &add<int> ? p(21) : 1;
}
