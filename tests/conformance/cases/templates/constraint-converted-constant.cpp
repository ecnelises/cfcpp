/* cf-test
purpose = "Compare fixed values after conversion to the declared parameter type, including a type supplied by an earlier argument."
clauses = ["temp.constr.atomic", "temp.type", "temp.constr.order"]
mode = "run"
result = 42
*/
namespace p_test {
template<class U>
concept Good = sizeof(U) > 0;
template<class T, int N> struct Nest {};
template<class T>
  requires Good<Nest<T, 1 + 1>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Nest<T, 2>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace p_test
namespace u_test {
template<class U>
concept Good = sizeof(U) > 0;
template<class T, long N> struct Nest {};
template<class T>
  requires Good<Nest<T, 2u>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Nest<T, 2>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace u_test
namespace dep_test {
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<class T, T V> struct Set {};
template<class T>
  requires Good<Box<T, Set<int, 3>>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Box<T, Set<int, 1 + 2>>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace dep_test
int main() {
  return p_test::run() == 42 && u_test::run() == 42 && dep_test::run() == 42
             ? 42
             : 1;
}
