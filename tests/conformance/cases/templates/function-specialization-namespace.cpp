/* cf-test
purpose = "A namespace-qualified specialization is shared with a using-declaration and a function pointer"
clauses = ["temp.expl.spec", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace N {
template<class T> int value(T t) { return 0; }
}
using N::value;
template<> int N::value<int>(int i) { return i; }
int main() {
  int (*p)(int) = &value<int>;
  return p(40) + N::value(2);
}
