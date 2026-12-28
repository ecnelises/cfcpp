/* cf-test
purpose = "Convert and transform each value in a nested pack, including a pack of length zero."
clauses = ["temp.constr.atomic", "temp.type", "temp.constr.order"]
mode = "run"
result = 42
*/
namespace v_test {
template<class U>
concept Good = sizeof(U) > 0;
template<class T, long... V> struct Nest {};
template<class T>
  requires Good<Nest<T, 1, 2, 3>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Nest<T, 01, 0x2, 1 + 2>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace v_test
namespace plus_test {
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<int... N> struct Sum {};
template<int... N> using Alias = Sum<(N + 1)...>;
template<class T>
  requires Good<Box<T, Sum<2, 3, 4>>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Box<T, Alias<1, 2, 3>>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace plus_test
namespace empty_test {
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<int... N> struct Sum {};
template<int... N> using Alias = Sum<N...>;
template<class T>
  requires Good<Box<T, Sum<>>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Box<T, Alias<>>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace empty_test
int main() {
  return v_test::run() == 42 && plus_test::run() == 42 &&
                 empty_test::run() == 42
             ? 42
             : 1;
}
