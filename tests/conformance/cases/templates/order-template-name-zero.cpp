/* cf-test
purpose = "Preserve a deduction of the template name when both argument packs are empty."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
template<class...> struct Many {};
template<template<class...> class G, template<class...> class J, class... Ts>
int pick(G<Ts...>, J<Ts...>) {
  return 1;
}
template<template<class...> class G, class... Ts> int pick(G<Ts...>, G<Ts...>) {
  return 42;
}
int main() { return pick(Many<>{}, Many<>{}); }
