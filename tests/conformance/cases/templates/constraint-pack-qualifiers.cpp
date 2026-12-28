/* cf-test
purpose = "Qualify each mapped type independently, including a pointer and a reference."
clauses = ["temp.constr.atomic", "temp.variadic", "temp.alias", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class U>
concept Good = sizeof(U) > 0;
template<class...> struct Box {};
template<class... U> using Alias = Box<const U...>;
template<class T>
  requires Good<Box<T *const, int &>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Alias<T *, int &>> && true)
int choose(T) {
  return 42;
}
int main() { return choose(1); }
