/* cf-test
purpose = "Keep the static property of the primary member declaration."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> struct A { static int value(); };
template<> int A<int>::value() { return 42; }
int main() { return A<int>::value(); }
