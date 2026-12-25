/* cf-test
purpose = "A member template of a specialization can use a renamed parameter and the namespace of its owner."
clauses = ["temp.expl.spec", "temp.mem"]
mode = "run"
result = 42
*/
namespace lib {
template<class T> struct Convert;
template<> struct Convert<int> { template<class U> static int f(U); };
}
template<class V> int lib::Convert<int>::f(V value) { return value; }
int main() { return lib::Convert<int>::f(42); }
