/* cf-test
purpose = "Follow transitive directives to a variable template."
clauses = ["temp.spec", "namespace.udir"]
mode = "run"
result = 42
*/
namespace N {
template<class T> inline constexpr int Value = 0;
template<class T> constexpr int get() { return Value<T>; }
} // namespace N
namespace Other {
using namespace N;
}
using namespace Other;
template<class T> inline constexpr int Value<T *> = 42;
int main() { return N::get<int *>() + N::Value<int *> - 42; }
