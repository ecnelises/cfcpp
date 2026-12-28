/* cf-test
purpose = "Distinguish a deduced size type from a constant converted to a fixed declared type."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
namespace prom_case {
template<auto N>
concept Good = N > 0;
template<class T>
concept Via = Good<sizeof(T)>;
template<class T>
  requires Good<sizeof(int)>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace prom_case
namespace reftype_case {
template<class U, U N>
concept Good = N > 0;
template<class T>
concept Via = Good<short, sizeof(T)>;
template<class T>
  requires Good<short, 4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace reftype_case
int main() {
  return prom_case::run() == 42 && reftype_case::run() == 42 ? 42 : 1;
}
