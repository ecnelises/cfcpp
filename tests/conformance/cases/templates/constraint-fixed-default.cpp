/* cf-test
purpose = "Respect fixed type defaults of a concept and use earlier types in class and concept value defaults."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type", "temp.param"]
mode = "run"
result = 42
*/
namespace default_case {
template<int V>
concept Positive = V > 0;
template<class T = int>
concept Via = Positive<sizeof(T)>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace default_case
namespace cls_case {
template<class T, int N = sizeof(T)> struct Tag {};
template<class T>
concept Good = sizeof(T) > 0;
template<class T>
  requires Good<Tag<int, 4>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Tag<int>> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace cls_case
namespace dflt_case {
template<class T, int V = sizeof(T)>
concept Good = V > 0;
template<class T>
  requires Good<int, 4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace dflt_case
int main() {
  return default_case::run() == 42 && cls_case::run() == 42 &&
                 dflt_case::run() == 42
             ? 42
             : 1;
}
