/* cf-test
purpose = "Compose non-type concept arguments and arithmetic defaults across a declaration-only interface."
clauses = ["module.interface", "temp.constr.atomic", "temp.constr.order", "temp.param"]
mode = "run"
result = 42
units = ["units/semantic_value_mapping.cppm"]
*/
import value_mapping;
template<class T> requires Span<T, 2, 3> constexpr int pick(T) { return 0; }
template<class U> requires Step<U, 1> constexpr int pick(U) { return 42; }
static_assert(pick(0) == 42);
int main() { return pick(0); }
