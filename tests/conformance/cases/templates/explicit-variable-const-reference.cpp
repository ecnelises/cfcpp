/* cf-test
purpose = "Preserve reference identity between two constants with the same value."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "run"
result = 42
*/
constexpr int a = 1, b = 1;
template<const int &N> constexpr int v = 2;
template<> constexpr int v<a> = 40;
int main() { return v<a> + v<b>; }
