/* cf-test
purpose = "Match a common template independently of a shared pack of arguments."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<template<class...> class G, template<class...> class J, class... Ts>
int pick(G<Ts...>, J<Ts...>) {
  return 1;
}
template<template<class...> class G, class... Ts> int pick(G<Ts...>, G<Ts...>) {
  return 42;
}
int main() { return pick(A<int>{}, A<int>{}); }
