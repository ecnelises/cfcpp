/* cf-test
purpose = "Preserve overloaded member operators and explicit/implicit conversion operators in semantic class templates."
clauses = ["over.oper", "class.conv.fct", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_template_ops.cppm"]
*/
import semantic_template_ops;

static_assert(FixedVec<int, 3>{{10, 42, 20}}[1] == 42);
static_assert(FixedVec<int, 3>{{10, 42, 20}}(1) == 42);
static_assert(static_cast<int>(FixedVec<int, 3>{{42, 0, 0}}) == 42);
static_assert(Adder<int>{20}(22) == 42);
static_assert((Adder<int>{20} + 22) == 42);
static_assert((-Adder<int>{-42}) == 42);
static_assert(static_cast<bool>(Adder<int>{1}));
static_assert(!Adder<int>{0});

int main() {
  FixedVec<int, 3> v{{10, 42, 20}};
  Adder<int> a{20};
  if (v[1] != 42 || v(1) != 42 || static_cast<int>(v) != 10 || a(22) != 42 ||
      (a + 22) != 42 || (-a) != -20 || !a)
    return 1;
  return v[1];
}
