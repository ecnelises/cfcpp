/* cf-test
purpose = "Match an enumeration declared in another namespace."
clauses = ["temp.deduct"]
mode = "run"
result = 42
*/
namespace N {
enum class F { mark = 42 };
}
using F = N::F;
template<class...> using void_t = void;
template<class T, class U = void> struct C {
  static constexpr int v = 0;
};
template<class T> struct C<T, void_t<decltype(T::mark)>> {
  static constexpr int v = 42;
};
int main() { return C<F>::v; }
