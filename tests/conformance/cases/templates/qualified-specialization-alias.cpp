/* cf-test
purpose = "Follow a namespace alias to the specialized variable template"
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
namespace A {
template <class T> inline constexpr int n = 0;
}
namespace B = A;
template <> inline constexpr int B::n<short> = 42;
int main() { return A::n<short>; }
