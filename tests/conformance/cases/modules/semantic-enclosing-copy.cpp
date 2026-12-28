/* cf-test
purpose = "Compare two viable copy constructors through the shared atom in a named refinement."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_copy.cppm"]
mode = "run"
result = 42
*/
import semantic_enclosing_copy;
int main() {
  X<A, B> x;
  return X<A, B>(x).result;
}
