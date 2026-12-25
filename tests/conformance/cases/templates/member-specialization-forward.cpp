/* cf-test
purpose = "Preserve default arguments across a forward member specialization and its definition."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> struct A { int f(int x = 40) const { return x; } };
template<> int A<int>::f(int) const;
template<> int A<int>::f(int x) const { return x + 2; }
int main() { return A<int>{}.f(); }
