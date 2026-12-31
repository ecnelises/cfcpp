/* cf-test
purpose = "Match a template with two arguments through a variadic template template parameter."
clauses = ["temp.deduct.type", "temp.arg.template"]
mode = "run"
result = 42
*/
template<class T, class U> struct Pair {};
template<template<class...> class G, template<class...> class J, class... Ts>
int pick(G<Ts...>, J<Ts...>) {
  return 1;
}
template<template<class...> class G, class... Ts> int pick(G<Ts...>, G<Ts...>) {
  return 42;
}
int main() { return pick(Pair<int, char>{}, Pair<int, char>{}); }
