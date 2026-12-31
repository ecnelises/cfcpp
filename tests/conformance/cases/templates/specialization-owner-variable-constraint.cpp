/* cf-test
purpose = "Order a constrained variable specialization through a using-declaration."
clauses = ["temp.spec", "temp.constr.order"]
mode = "run"
result = 42
*/
int answer() { return 11; }
namespace N {
int answer() { return 42; }
template<class T> inline constexpr int P = 0;
} // namespace N
using N::P;
template<class T>
  requires(sizeof(T) == 4)
inline constexpr int P<T> = 42;
int main() { return N::P<int> + N::P<char>; }
