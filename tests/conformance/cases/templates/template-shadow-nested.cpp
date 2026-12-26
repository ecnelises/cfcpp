/* cf-test
purpose = "An inner template head ends with its template template parameter."
clauses = ["temp.local"]
mode = "constexpr"
*/
template<class T> struct Tag { T value; };
template<template<class T> class F, template<class T> class G>
constexpr int read(F<int> a, G<int> b) {
  return a.value + b.value;
}
static_assert(read<Tag, Tag>({21}, {21}) == 42);
