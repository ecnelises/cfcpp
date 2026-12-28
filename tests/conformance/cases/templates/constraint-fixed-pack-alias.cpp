/* cf-test
purpose = "Map each element of a type pack to a size in an alias template."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type", "temp.alias", "temp.variadic"]
mode = "run"
result = 42
*/
template<int... Vs> struct Pack {};
template<class... Ts> using Via = Pack<sizeof(Ts)...>;
template<class U>
concept Good = sizeof(U) > 0;
template<class T>
  requires Good<Pack<4, 1>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Via<int, char>> && true)
int choose(T) {
  return 42;
}
int main() { return choose(0); }
