/* cf-test
purpose = "Separate boolean and integer arguments with the same value."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<auto V> constexpr bool value = false;
template<> constexpr bool value<true> = true;
template<> constexpr bool value<1> = false;
static_assert(value<true> && !value<1>);
int main() { return 42; }
