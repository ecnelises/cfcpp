/* cf-test
purpose = "Order class specializations using a required leading argument."
clauses = ["temp.spec.partial.order", "temp.variadic", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.variadic", "temp.deduct.partial"]
*/
template<class T, class U> struct Pair {};
template<class...> struct Choice {
  static constexpr int value = 0;
};
template<template<class...> class G, class... Ts> struct Choice<G<Ts...>> {
  static constexpr int value = 1;
};
template<template<class...> class G, class T, class... Ts>
struct Choice<G<T, Ts...>> {
  static constexpr int value = 42;
};
int main() { return Choice<Pair<int, char>>::value; }
