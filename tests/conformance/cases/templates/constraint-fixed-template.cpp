/* cf-test
purpose = "Apply the mapped class template to a fixed argument in the lexical context of the concept."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type", "temp.arg.template"]
mode = "run"
result = 42
*/
namespace targ_case {
template<class U> struct Wrap {
  U v;
};
template<int N>
concept Positive = N > 0;
template<template<class> class C>
concept Via = Positive<sizeof(C<int>)>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<Wrap> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace targ_case
namespace targdep_case {
template<class U> struct Wrap {
  U v;
};
template<int N>
concept Positive = N > 0;
template<template<class> class C, class T>
concept Via = Positive<sizeof(C<T>)>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<Wrap, int> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace targdep_case
int main() {
  return targ_case::run() == 42 && targdep_case::run() == 42 ? 42 : 1;
}
