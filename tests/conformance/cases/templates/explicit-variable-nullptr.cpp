/* cf-test
purpose = "Separate a deduced nullptr value from a typed null pointer."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<auto N> constexpr int v = 2;
template<> constexpr int v<nullptr> = 40;
int main() { return v<nullptr> + v<static_cast<int *>(nullptr)>; }
