/* cf-test
purpose = "Select a variable template pointer specialization from nested namespaces"
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
namespace N::A {
template <class T> inline constexpr int v = 0;
constexpr int k = 42;
} // namespace N::A
template <class T> inline constexpr int N::A::v<T *> = k;
int main() { return N::A::v<long *>; }
