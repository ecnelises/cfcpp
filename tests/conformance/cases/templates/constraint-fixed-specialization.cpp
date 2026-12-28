/* cf-test
purpose = "Keep the type of a specialization after converting one of its constant arguments."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
namespace argval_case {
template<int N> struct Tag {
  static constexpr int value = N + 1;
};
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<T::value>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<Tag<3>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace argval_case
namespace argmixed_case {
template<class U, int N> struct Tag {
  static constexpr int value = N + 1;
};
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<T::value>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<Tag<int, 3>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace argmixed_case
int main() {
  return argval_case::run() == 42 && argmixed_case::run() == 42 ? 42 : 1;
}
