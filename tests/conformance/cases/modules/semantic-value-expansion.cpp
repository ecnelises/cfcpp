/* cf-test
purpose = "Expand type and constant packs at a variable template-id, including empty packs and nested applications."
clauses = ["module.interface", "temp.variadic", "temp.arg"]
units = ["units/semantic_value_expansion.cppm"]
mode = "run"
result = 42
*/
import semantic_value_expansion;
static_assert(arity<>() == 0);
static_assert(arity<int, char, int>() == 3);
static_assert(sum<>() == 0);
static_assert(sum<1, 2, 4>() == 7);
static_assert(twice<-2>() == 0);
int main() { return sum<20, 22>(); }
