/* cf-test
purpose = "Form a default array type with a constant or mapped bound before taking its size."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type", "dcl.array"]
mode = "run"
result = 42
*/
namespace arraydefault_case {
template<int N>
concept Good = N > 0;
template<class T, class U = T[3]>
concept Via = Good<sizeof(U)>;
template<class T>
  requires Good<12>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace arraydefault_case
namespace arrsz_case {
template<int N>
concept Good = N > 0;
template<class T, int N = 3, class U = T[N]>
concept Via = Good<sizeof(U)>;
template<class T>
  requires Good<12>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace arrsz_case
int main() {
  return arraydefault_case::run() == 42 && arrsz_case::run() == 42 ? 42 : 1;
}
