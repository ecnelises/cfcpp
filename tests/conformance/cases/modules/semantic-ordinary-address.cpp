/* cf-test
purpose = "Take the address of an ordinary function template specialization in an importer."
clauses = ["module.reach", "temp.inst", "temp.fct.spec"]
units = ["units/semantic_ordinary_address.cppm"]
mode = "run"
result = 42
*/
import semantic_ordinary_address;
using Fn = int (*)(int);
int main() {
  Fn p = &inc<int>;
  return p(41);
}
