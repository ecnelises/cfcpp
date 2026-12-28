/* cf-test
purpose = "Leave positional arguments symbolic while folding unrelated fixed subexpressions."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
namespace dep_case {
template<class T, int V = sizeof(T)>
concept Good = V > 0;
template<class T>
  requires Good<T, sizeof(T)>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<T> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace dep_case
namespace depwrap_case {
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<sizeof(T)>;
template<class T>
  requires Positive<sizeof(T)>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<T> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace depwrap_case
namespace mixed_case {
template<class T, int N>
concept Positive = N > 0;
template<class T, class U>
concept Via = Positive<T, sizeof(U)>;
template<class T>
  requires Positive<T, 4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<T, int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace mixed_case
namespace mixedfixed_case {
template<int N>
concept Positive = N > 0;
template<int K, class T>
concept Via = Positive<sizeof(T)>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<sizeof(T), int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace mixedfixed_case
int main() {
  return dep_case::run() == 42 && depwrap_case::run() == 42 &&
                 mixed_case::run() == 42 && mixedfixed_case::run() == 42
             ? 42
             : 1;
}
