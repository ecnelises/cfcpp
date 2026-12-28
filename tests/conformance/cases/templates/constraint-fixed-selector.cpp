/* cf-test
purpose = "A qualified member or global name stays distinct from a same-spelled parameter."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
constexpr int value = 4;
namespace shadow_case {
struct S {
  static constexpr int value = 4;
};
template<int N>
concept Positive = N > 0;
template<class T, class value>
concept Via = Positive<T::value>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<S, float> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace shadow_case
namespace global_case {
struct U {
  int n;
};
template<int N>
concept Positive = N > 0;
template<U value>
concept Via = Positive<::value>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<U{0}> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace global_case
int main() {
  return shadow_case::run() == 42 && global_case::run() == 42 ? 42 : 1;
}
