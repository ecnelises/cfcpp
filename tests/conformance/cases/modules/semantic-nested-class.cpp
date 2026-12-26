/* cf-test
purpose = "Support nested structs and classes inside semantic class templates"
clauses = ["module.interface", "class.nest", "temp.class"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_nested_class.cppm"]
*/
import semantic_nested_class;

using In = Outer<int>::Inner;
using Val = In::value_type;
using Leaf = In::Leaf;

static_assert(In::scale == 2);
static_assert(static_cast<int>(In::Kind::Scaled) == 2);
static_assert(In{21}.doubled() == 42);
static_assert(Leaf{42}.get() == 42);

int main() {
  In x{21};
  Leaf lf{Val(42)};
  Outer<int> o{10};
  return (x.doubled() == 42 && lf.get() == 42 && o.base == 10 &&
          static_cast<int>(In::Kind::Basic) == 1)
             ? 0
             : 1;
}
