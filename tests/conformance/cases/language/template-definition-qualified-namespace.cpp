/* cf-test
purpose = "Define a namespace member template without treating the namespace as a class."
clauses = ["namespace.def","temp.over.link"]
mode = "run"
result = 42
*/
namespace A {
template <class T> int f(T);
}
template <class U> int A::f(U x) { return x; }
int main() { return A::f(42); }
