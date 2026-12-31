/* cf-test
purpose = "Compare pointer patterns within a pack of template arguments."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
template<class T, class U> struct Pair {};
template<template<class...> class G, class... Ts> int pick(G<Ts...>) {
  return 1;
}
template<template<class...> class G, class... Ts> int pick(G<Ts *...>) {
  return 42;
}
int main() { return pick(Pair<int *, char *>{}); }
