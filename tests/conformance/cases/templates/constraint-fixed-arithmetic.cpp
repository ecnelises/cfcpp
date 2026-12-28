/* cf-test
purpose = "Evaluate mapped arithmetic and a conditional using earlier type and value arguments."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
namespace opt_case {
template<int V>
concept Positive = V > 0;
template<class T>
concept Via = Positive<sizeof(T) + 2>;
template<class T>
  requires Positive<6>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace opt_case
namespace cond_case {
template<int V>
concept Positive = V > 0;
template<class T>
concept Via = Positive < sizeof(T) == 4 ? 1 : 2 > ;
template<class T>
  requires Positive<1>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace cond_case
namespace arithmetic_case {
template<int N>
concept Positive = N > 0;
template<class T, int N>
concept Via = Positive<sizeof(T) + N>;
template<class T>
  requires Positive<7>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int, 3> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace arithmetic_case
namespace double_case {
template<int N>
concept Positive = N > 0;
template<class T, class U>
concept Via = Positive<sizeof(T) + sizeof(U)>;
template<class T>
  requires Positive<12>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int, double> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace double_case
int main() {
  return opt_case::run() == 42 && cond_case::run() == 42 &&
                 arithmetic_case::run() == 42 && double_case::run() == 42
             ? 42
             : 1;
}
