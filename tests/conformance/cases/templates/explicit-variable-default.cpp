/* cf-test
purpose = "Apply the primary default before registering an explicit variable specialization."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<class T, auto V = 42u> constexpr int value = 2;
template<> constexpr int value<int> = 40;
int main() { return value<int, 42u> + value<int, 42>; }
