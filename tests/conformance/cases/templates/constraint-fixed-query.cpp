/* cf-test
purpose = "Use fixed types in size and alignment queries, including pointer and array operands."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type", "expr.sizeof", "expr.alignof"]
mode = "run"
result = 42
*/
namespace size_case {
template<int V>
concept Positive = V > 0;
template<class T>
concept Via = Positive<sizeof(T)>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace size_case
namespace sizep_case {
template<int V>
concept Positive = V > 0;
template<class T>
concept Via = Positive<sizeof(T *)>;
template<class T>
  requires Positive<8>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<float> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace sizep_case
namespace align_case {
template<int V>
concept Positive = V > 0;
template<class T>
concept Via = Positive<alignof(T)>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace align_case
namespace bytes_case {
template<int V>
concept Positive = V > 0;
template<class T>
concept Via = Positive<sizeof(T[3])>;
template<class T>
  requires Positive<12>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace bytes_case
int main() {
  return size_case::run() == 42 && sizep_case::run() == 42 &&
                 align_case::run() == 42 && bytes_case::run() == 42
             ? 42
             : 1;
}
