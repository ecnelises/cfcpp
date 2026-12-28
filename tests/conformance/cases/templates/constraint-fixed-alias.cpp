/* cf-test
purpose = "Compose a size query in an alias even when a different argument stays dependent."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type", "temp.alias"]
mode = "run"
result = 42
*/
namespace alias_case {
template<class T, int> struct Tag {};
template<class T> using Sized = Tag<T, sizeof(T)>;
template<class T>
concept Good = sizeof(T) > 0;
template<class T>
  requires Good<Tag<int, 4>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Sized<int>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace alias_case
namespace ev_case {
template<class A>
concept S = sizeof(A) > 0;
template<class, int N> struct X {};
template<class T, class U> using Y = X<T, sizeof(U)>;
template<class T>
  requires S<X<T, 4>>
int choose(T) {
  return 1;
}
template<class T>
  requires(S<Y<T, int>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace ev_case
int main() { return alias_case::run() == 42 && ev_case::run() == 42 ? 42 : 1; }
