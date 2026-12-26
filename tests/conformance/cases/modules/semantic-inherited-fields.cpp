/* cf-test
purpose = "Semantic class templates support unqualified inherited field access from concrete bases and this->field access from dependent bases in methods and constructors."
clauses = ["module.interface", "class.derived"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_inherited_fields.cppm"]
*/
import semantic_inherited_fields;

static_assert(ConcreteDerived<int>{12}.total() == 42);
static_assert(DepDerived<int>{20, 22}.sum() == 42);
static_assert(EmptyDepDerived<int>{42}.read() == 42);

int main() {
  ConcreteDerived<int> c{12};
  DepDerived<int> d{20, 22};
  EmptyDepDerived<int> e{42};
  return (c.total() == 42 && d.sum() == 42) ? e.read() : 1;
}
