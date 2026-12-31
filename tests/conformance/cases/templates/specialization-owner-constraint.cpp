/* cf-test
purpose = "Order a constrained class specialization through a directive."
clauses = ["temp.spec", "temp.constr.order"]
mode = "run"
result = 42
*/
int answer() { return 11; }
namespace N {
int answer() { return 42; }
template<class T> struct P {
  static constexpr int v = 0;
};
} // namespace N
using namespace N;
template<class T>
  requires(sizeof(T) == 4)
struct P<T> {
  static constexpr int v = 42;
};
int main() { return N::P<int>::v + N::P<char>::v; }
