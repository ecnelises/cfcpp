/* cf-test
purpose = "Support requires-expressions in semantic concepts and templates"
clauses = ["module.interface", "expr.prim.req", "temp.constr.decl"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_requires_expr.cppm"]
*/
import semantic_requires_expr;

static_assert(Addable<int>);
static_assert(!Addable<Holder>);
static_assert(HasValueType<Holder>);
static_assert(!HasValueType<int>);
static_assert(NoexceptInc<int>);
static_assert(SameWidth<int, float>);
static_assert(!SameWidth<int, long long>);
static_assert(ReturnsIntWidth<Holder>);
static_assert(!ReturnsIntWidth<WideHolder>);

static_assert(sum2(20, 22) == 42);
static_assert(type_size<Holder>() == sizeof(int));
static_assert(read_val(Holder{42}) == 42);

int main() {
  Holder h{42};
  return (sum2(20, 22) == 42 && read_val(h) == 42) ? 0 : 1;
}
