/* cf-test
purpose = "Substitute a nested type after finding an imported primary with a default argument."
clauses = ["temp.spec", "temp.deduct"]
mode = "run"
result = 42
*/
int answer() { return 11; }
namespace N {
int answer() { return 42; }
template<class, class = void> struct P {
  static constexpr int v = 0;
};
} // namespace N
using namespace N;
template<class...> using Void = void;
template<class T> struct P<T, Void<typename T::Type>> {
  static constexpr int v = 42;
};
struct Yes {
  using Type = int;
};
int main() { return N::P<Yes>::v + N::P<int>::v; }
