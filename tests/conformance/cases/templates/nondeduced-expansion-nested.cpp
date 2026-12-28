/* cf-test
purpose = "Deduce a template name independently of its arguments and deduce from a list enclosing a non-deduced list."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
namespace ttp_test {
template<class... T> struct List {};
template<template<class...> class C, class... U>
int choose(C<U..., int>, List<U...>) {
  return 40 + sizeof...(U);
}
int choose(...) { return 1; }
int run() { return choose(List<char, short, int>{}, List<char, short>{}); }
} // namespace ttp_test
namespace v_test {
template<class... T> struct List {};
template<class... T> struct Alt {};
template<class... U> int choose(List<Alt<U..., int>, U...>) {
  return 40 + sizeof...(U);
}
int choose(...) { return 1; }
int run() { return choose(List<Alt<long, char, int>, long, char>{}); }
} // namespace v_test
int main() { return ttp_test::run() == 42 && v_test::run() == 42 ? 42 : 1; }
