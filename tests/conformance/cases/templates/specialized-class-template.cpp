/* cf-test
purpose = "The only template-head in an out-of-class member template definition belongs to the member."
clauses = ["temp.expl.spec", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct Convert;
template<> struct Convert<int> { template<class U> int f(U); };
template<class V> int Convert<int>::f(V n) { return n; }
int main() { return Convert<int>{}.f(42); }
