/* cf-test
purpose = "Normalize equivalent integer specifier sequences inside mapped template-ids while retaining qualifiers."
clauses = ["temp.constr.atomic", "temp.type", "temp.constr.order"]
mode = "run"
result = 42
*/
namespace uint_test {
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<class T>
  requires Good<Box<T, unsigned long>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Box<T, long unsigned int>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace uint_test
namespace sint_test {
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<class T>
  requires Good<Box<T, const int *>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Box<T, signed const *>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace sint_test
namespace alias_test {
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
using Half = short;
template<class T>
  requires Good<Box<T, Half>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Box<T, signed short int>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace alias_test
int main() {
  return uint_test::run() == 42 && sint_test::run() == 42 &&
                 alias_test::run() == 42
             ? 42
             : 1;
}
