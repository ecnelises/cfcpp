/* cf-test
purpose = "Deduce the class specialization's template with no supplied arguments."
clauses = ["temp.spec.partial.order", "temp.variadic", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.variadic", "temp.deduct.partial"]
*/
template<class...> struct Many {};
template<class...> struct Choice {
  static constexpr int value = 0;
};
template<template<class...> class G, template<class...> class J, class... Ts>
struct Choice<G<Ts...>, J<Ts...>> {
  static constexpr int value = 1;
};
template<template<class...> class G, class... Ts>
struct Choice<G<Ts...>, G<Ts...>> {
  static constexpr int value = 42;
};
int main() { return Choice<Many<>, Many<>>::value; }
