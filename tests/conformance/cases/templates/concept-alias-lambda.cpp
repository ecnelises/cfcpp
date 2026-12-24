/* cf-test
purpose = "Constrain a lambda type parameter through a namespace alias"
clauses = ["temp.constr", "namespace.alias"]
mode = "run"
result = 42
*/
namespace Long {
template <class T>
concept Tiny = sizeof(T) == 1;
}
namespace N = Long;
int main() {
  auto f = []<N::Tiny T>(T) { return 42; };
  return f('a');
}
