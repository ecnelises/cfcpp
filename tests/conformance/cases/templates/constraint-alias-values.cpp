/* cf-test
purpose = "Preserve the identity of fixed enumeration, address and structural arguments in a nested class specialization."
clauses = ["temp.constr.atomic", "temp.type", "temp.constr.order"]
mode = "run"
result = 42
*/
namespace enum_test {
template<class U>
concept Good = sizeof(U) > 0;
enum class Kind { small, large };
constexpr Kind k = Kind::small;
template<class T, Kind K> struct Nest {};
template<class T>
  requires Good<Nest<T, Kind::small>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Nest<T, k>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace enum_test
namespace addr_test {
template<class U>
concept Good = sizeof(U) > 0;
int x = 1;
constexpr auto px = &x;
template<class T, int *P> struct Nest {};
template<class T>
  requires Good<Nest<T, &x>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Nest<T, px>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace addr_test
namespace rec_test {
template<class U>
concept Good = sizeof(U) > 0;
struct Pair {
  int a, b;
};
constexpr Pair key{1, 2};
template<class T, Pair P> struct Nest {};
template<class T>
  requires Good<Nest<T, Pair{1, 2}>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Nest<T, key>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace rec_test
int main() {
  return enum_test::run() == 42 && addr_test::run() == 42 &&
                 rec_test::run() == 42
             ? 42
             : 1;
}
