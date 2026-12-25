/* cf-test
purpose = "Use the specialized body instead of an inline primary definition."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> struct A { int value() const { return 17; } };
template<> int A<int>::value() const { return 42; }
int main() { A<int> a; return a.value(); }
