/* cf-test
purpose = "Substitute fixed elements without guessing the value of a dependent element or the size of an unknown pack."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type", "temp.variadic"]
mode = "run"
result = 42
*/
namespace rpack_case {
template<int... Vs>
concept Many = ((Vs > 0) && ...);
template<class... Ts>
concept Via = Many<sizeof(Ts)...>;
template<class T>
  requires Many<4, 1>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int, char> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace rpack_case
namespace pempty_case {
template<int... Vs>
concept Many = ((Vs > 0) && ...);
template<class... Ts>
concept Via = Many<sizeof(Ts)...>;
template<class T>
  requires Many<>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace pempty_case
namespace mpack_case {
template<int... Vs>
concept Many = ((Vs > 0) && ...);
template<class... Ts>
concept Via = Many<sizeof(Ts)...>;
template<class T>
  requires Many<4, sizeof(T)>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<int, T> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace mpack_case
int main() {
  return rpack_case::run() == 42 && pempty_case::run() == 42 &&
                 mpack_case::run() == 42
             ? 42
             : 1;
}
