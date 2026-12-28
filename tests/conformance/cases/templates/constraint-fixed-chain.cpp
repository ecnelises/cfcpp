/* cf-test
purpose = "Propagate actual types through successive defaults and nested concept-ids."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
namespace outer_case {
template<int N>
concept Positive = N > 0;
template<class V, int N = sizeof(V)>
concept Inner = Positive<N>;
template<class T>
concept Outer = Inner<T>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Outer<int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace outer_case
namespace defaultchain_case {
template<int N>
concept Positive = N > 0;
template<class T, class U = T, int N = sizeof(U)>
concept Via = Positive<N + sizeof(U)>;
template<class T>
  requires Positive<8>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace defaultchain_case
namespace composed_case {
template<int N>
concept Positive = N > 0;
template<class V>
concept Inner = Positive<sizeof(V)>;
template<class U>
concept Mid = Inner<U>;
template<class T>
concept Outer = Mid<T>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Outer<int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace composed_case
int main() {
  return outer_case::run() == 42 && defaultchain_case::run() == 42 &&
                 composed_case::run() == 42
             ? 42
             : 1;
}
