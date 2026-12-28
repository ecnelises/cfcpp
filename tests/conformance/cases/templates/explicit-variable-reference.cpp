/* cf-test
purpose = "Compare explicit reference arguments by the identity of the object."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "run"
result = 42
*/
int a = 0, b = 0;
template<int &N> constexpr int v = 2;
template<> constexpr int v<a> = 40;
int main() { return v<a> + v<b>; }
