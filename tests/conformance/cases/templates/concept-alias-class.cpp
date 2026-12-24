/* cf-test
purpose = "Qualify a class template constraint through an outer alias"
clauses = ["temp.constr", "namespace.alias"]
mode = "run"
result = 42
*/
namespace Long::Defs {
template <class T>
concept Tiny = sizeof(T) == 1;
}
namespace N = Long;
template <N::Defs::Tiny T> struct X {
  static constexpr int value = 42;
};
int main() { return X<char>::value; }
