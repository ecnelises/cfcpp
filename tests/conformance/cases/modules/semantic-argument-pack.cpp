/* cf-test
purpose = "Expand a braced argument once per pack element, including an empty pack."
clauses = ["module.import", "dcl.init.list", "expr.call", "temp.variadic"]
units = ["units/semantic_argument_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_argument_pack;
struct Item { int n; };
struct Add {
  constexpr int operator()(Item a, Item b) const { return a.n + b.n; }
  constexpr int operator()() const { return 0; }
};
static_assert(from_each(Add{}) == 0);
static_assert(from_each(Add{}, 13, 29) == 42);
int main() { return from_each(Add{}, 40, 2); }
