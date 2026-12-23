/* cf-test
purpose = "Look up the initializer of a variable specialization in its primary namespace"
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
namespace A {
template <class> inline constexpr int i = 1;
constexpr int n = 42;
} // namespace A
template <> inline constexpr int A::i<int> = n;
int main() { return A::i<int> + A::i<char> - 1; }
