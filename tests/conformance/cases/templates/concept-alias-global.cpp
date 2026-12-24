/* cf-test
purpose = "Resolve a leading global namespace alias before concept arguments"
clauses = ["temp.constr", "namespace.alias"]
mode = "run"
result = 42
*/
namespace Long {
template <class T, class U>
concept Big = sizeof(T) > sizeof(U);
}
namespace N = Long;
struct X {
  template <::N::Big<char> T> int get(T) { return 42; }
};
int main() { return X{}.get(123); }
