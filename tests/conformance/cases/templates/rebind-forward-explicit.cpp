/* cf-test
purpose = "An explicit specialization after an unevaluated use remains distinct when the primary is defined."
clauses = ["temp.inst", "temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> int get(T);
using Result = decltype(get(1));
template<> int get<int>(int) { return 42; }
template<class U> int get(U) { return 0; }
int main() { return get(2); }
