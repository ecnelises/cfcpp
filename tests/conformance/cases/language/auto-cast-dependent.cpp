/* cf-test
purpose = "Deduce the result type inside a function template."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
template <class T> constexpr auto add(T i) { return auto(i) + auto{i}; }
static_assert(add(21) == 42);
int main() { return add(21); }
