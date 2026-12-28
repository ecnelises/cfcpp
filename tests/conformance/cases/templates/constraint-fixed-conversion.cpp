/* cf-test
purpose = "Evaluate explicit conversions whose target type came from an outer concept-id."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
namespace staticcast_case {
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<static_cast<T>(4)>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<short> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace staticcast_case
namespace cast_case {
template<int V>
concept Positive = V > 0;
template<class T>
concept Via = Positive<int(T{6})>;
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
} // namespace cast_case
namespace vt_case {
template<int V>
concept Positive = V > 0;
template<class T>
concept Via = Positive<T(5)>;
template<class T>
  requires Positive<5>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<long> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace vt_case
int main() {
  return staticcast_case::run() == 42 && cast_case::run() == 42 &&
                 vt_case::run() == 42
             ? 42
             : 1;
}
