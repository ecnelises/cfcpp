/* cf-test
purpose = "Recognize an aliased concept on an invented type parameter"
clauses = ["temp.constr", "namespace.alias"]
mode = "run"
result = 42
*/
namespace Long {
template <class T>
concept Tiny = sizeof(T) == 1;
}
namespace N = Long;
int get(N::Tiny auto) { return 42; }
int get(...) { return 0; }
int main() { return get('a') - get(123); }
