/* cf-test
purpose = "Keep a scoped enumerator distinct from its underlying value in a variable template."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "run"
result = 42
*/
enum class E { value = 7 };
template<auto N> constexpr int v = 2;
template<> constexpr int v<E::value> = 40;
int main() { return v<E::value> + v<7>; }
