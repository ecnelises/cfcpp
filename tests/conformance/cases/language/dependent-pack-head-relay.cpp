/* cf-test
purpose = "Preserve a matched template through an alias forwarding it to another template."
clauses = ["temp.arg.template", "temp.alias"]
mode = "run"
result = 42
*/
template<class T, int... I> struct Sum {
  static constexpr int value = (0 + ... + I);
};
template<template<class U, U...> class C> using Forward = C<long, 20, 22>;
template<template<class U, U...> class C> using Relay = Forward<C>;
int main() { return Relay<Sum>::value; }
