/* cf-test
purpose = "Match a direct size query against a composed parameter mapping."
clauses = ["module.import", "temp.constr.order", "temp.constr.atomic"]
units = ["units/semantic_outer_size_concept.cppm"]
mode = "run"
result = 42
*/
import semantic_outer_size_concept;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
