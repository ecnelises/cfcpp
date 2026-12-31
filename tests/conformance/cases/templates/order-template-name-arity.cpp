/* cf-test
purpose = "Prefer a fixed-length application over a pack."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
template<class T, class U> struct Pair {};
template<template<class...> class G, class... Ts> int pick(G<Ts...>) {
  return 1;
}
template<template<class...> class G, class T, class U> int pick(G<T, U>) {
  return 42;
}
int main() { return pick(Pair<int, char>{}); }
