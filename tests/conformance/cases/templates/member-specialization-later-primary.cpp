/* cf-test
purpose = "A later definition of the primary must leave a prior specialization intact."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> struct A { int f() const; };
template<> int A<int>::f() const { return 40; }
template<class T> int A<T>::f() const { return 2; }
int main() { return A<int>{}.f() + A<char>{}.f(); }
