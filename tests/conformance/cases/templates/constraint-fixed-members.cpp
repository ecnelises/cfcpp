/* cf-test
purpose = "Look up a constant, scoped enumerator or constexpr function through the mapped type."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
namespace arg_case {
struct S {
  static constexpr int value = 6;
};
template<int V>
concept Positive = V > 0;
template<class T>
concept Via = Positive<T::value>;
template<class T>
  requires Positive<6>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<S> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace arg_case
namespace enum_case {
enum class E { value = 6 };
template<int V>
concept Positive = V > 0;
template<class T>
concept Via = Positive<int(T::value)>;
template<class T>
  requires Positive<6>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<E> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace enum_case
namespace calc_case {
struct S {
  static constexpr int f() { return 4; }
};
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<T::f()>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<S> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace calc_case
int main() {
  return arg_case::run() == 42 && enum_case::run() == 42 &&
                 calc_case::run() == 42
             ? 42
             : 1;
}
