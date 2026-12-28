/* cf-test
purpose = "Compute a default from a converted value after crossing an alias boundary."
clauses = ["temp.constr.atomic", "temp.type", "temp.constr.order"]
mode = "run"
result = 42
*/
namespace def_test {
template<class U>
concept Good = sizeof(U) > 0;
template<class T, int N, int M = N + 1> struct Nest {};
template<class T>
  requires Good<Nest<T, 2>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Nest<T, 2, 3>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace def_test
namespace ndef_test {
template<class U>
concept Good = sizeof(U) > 0;
template<class T, long A, long B = A + 1> struct Span {};
template<class X, int K> using Alias = Span<X, K + 1>;
template<class T>
  requires Good<Span<T, 2, 3>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Alias<T, 1>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace ndef_test
int main() { return def_test::run() == 42 && ndef_test::run() == 42 ? 42 : 1; }
