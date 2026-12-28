/* cf-test
purpose = "Constrain the return type of an expression with a dependent class specialization."
clauses = ["module.interface", "module.import", "expr.prim.req.compound", "temp.constr.normal"]
units = ["units/semantic_concept_return_class.cppm"]
mode = "run"
result = 42
*/
import semantic_concept_return_class;
struct First {
  int member;
  int get() { return member; }
};
struct Second {
  double member;
  int get() { return 0; }
};
static_assert(Reader<First> && !Reader<Second>);
int main() { return 42; }
