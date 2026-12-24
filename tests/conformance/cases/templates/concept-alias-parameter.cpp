/* cf-test
purpose = "Constrain a template parameter through a namespace alias"
clauses = ["temp.constr", "namespace.alias"]
mode = "run"
result = 42
*/
namespace Long {
template <class T>
concept Tiny = sizeof(T) == 1;
}
namespace N = Long;
template <N::Tiny T> int get(T) { return 42; }
int get(...) { return 0; }
int main() { return get('a') - get(123); }
