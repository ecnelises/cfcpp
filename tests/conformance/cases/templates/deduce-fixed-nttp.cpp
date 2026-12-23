/* cf-test
purpose = "Check integral template arguments while searching base class specializations."
clauses = ["temp.deduct.call", "temp.deduct.type"]
mode = "run"
result = 42
*/
template <int N, class T> struct Code {};
struct Both : Code<2, char>, Code<3, long long> {};
template <class T> int pick(Code<3, T>) { return int(sizeof(T)) + 34; }
int main() { return pick(Both{}); }
