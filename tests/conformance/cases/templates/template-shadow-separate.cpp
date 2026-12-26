/* cf-test
purpose = "A parameter name is local to its own declaration or template template head."
clauses = ["temp.local"]
mode = "constexpr"
*/
template<class T> struct Box;
template<class U> struct Box { U T; };
template<template<class T> class F, class T>
constexpr T read(F<T> value) {
  return value.T;
}
static_assert(read<Box, int>(Box<int>{42}) == 42);
