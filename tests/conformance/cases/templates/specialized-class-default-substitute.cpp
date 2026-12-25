/* cf-test
purpose = "Apply a dependent default argument when binding the specialization to the primary."
clauses = ["temp.expl.spec", "temp.arg"]
mode = "run"
result = 42
*/
template<class T, class U = T> struct Pair { static int f() { return 0; } };
template<> struct Pair<int> { static int f() { return 42; } };
int main() { return Pair<int, int>::f() + Pair<int, char>::f(); }
