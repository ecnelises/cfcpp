/* cf-test
purpose = "An expansion pattern can use the same parameter pack separately in an inner expansion."
clauses = ["temp.constr.atomic", "temp.variadic", "temp.alias", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<class... U> using Alias = Box<Box<U, Box<U...>>...>;
template<class T>
  requires Good<Box<Box<T, Box<T, int>>, Box<int, Box<T, int>>>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Alias<T, int>> && true)
int choose(T) {
  return 42;
}
int main() { return choose(1); }
