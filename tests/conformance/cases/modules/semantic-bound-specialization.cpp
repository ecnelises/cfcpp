/* cf-test
purpose = "Select an explicit imported specialization with a dependent constant parameter type."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_specialization.cppm"]
mode = "run"
result = 42
*/
import semantic_bound_specialization;
int main() {
  Tag<int, 2> a{40};
  Tag<long, 2> b{2};
  return a.value + b.n;
}
