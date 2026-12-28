/* cf-test
purpose = "Preserve a fixed pointer, reference, array and cv-qualified type through sizeof."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
namespace sizeofptr_case {
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<sizeof(T)>;
template<class T>
  requires Positive<8>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int *> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace sizeofptr_case
namespace ref_case {
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<sizeof(T)>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int &> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace ref_case
namespace arr_case {
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<sizeof(T)>;
template<class T>
  requires Positive<12>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int[3]> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace arr_case
namespace Const_case {
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<sizeof(T)>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<const int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace Const_case
int main() {
  return sizeofptr_case::run() == 42 && ref_case::run() == 42 &&
                 arr_case::run() == 42 && Const_case::run() == 42
             ? 42
             : 1;
}
