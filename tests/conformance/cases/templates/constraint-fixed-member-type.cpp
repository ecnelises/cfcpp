/* cf-test
purpose = "Resolve a member type through a fixed class or class template specialization."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
namespace qual_case {
struct Ref {
  using type = int;
};
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<sizeof(typename T::type)>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<Ref> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace qual_case
namespace qual2_case {
template<class U> struct Ref {
  using type = U;
};
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<sizeof(typename T::type)>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<Ref<int>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace qual2_case
int main() {
  return qual_case::run() == 42 && qual2_case::run() == 42 ? 42 : 1;
}
