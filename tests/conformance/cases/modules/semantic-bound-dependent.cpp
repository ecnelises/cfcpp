/* cf-test
purpose = "Mix a dependent member type with a separately typed default."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_dependent.cppm"]
mode = "run"
result = 42
*/
import semantic_bound_dependent;
struct A {
  using type = int;
};
int main() { return Total<A, unsigned, 40>::value; }
