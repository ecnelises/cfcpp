/* cf-test
purpose = "A variadic alias can map an empty pack or leave the pack empty after applying dependent defaults."
clauses = ["temp.constr.atomic", "temp.variadic", "temp.alias", "temp.constr.order"]
mode = "run"
result = 42
*/
namespace test_z {
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<class... U> using Alias = Box<U...>;
template<class T>
  requires Good<Box<>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Alias<>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace test_z
namespace test_def {
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<class A, class B = A *, class... U> using Alias = Box<B, U..., A>;
template<class T>
  requires Good<Box<T *, T>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Alias<T>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(1); }
} // namespace test_def
int main() { return test_z::run() == 42 && test_def::run() == 42 ? 42 : 1; }
