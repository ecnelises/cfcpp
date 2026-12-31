/* cf-test
purpose = "Rank a qualified fixed template argument against a free template argument."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<template<class> class T> struct Key {};
namespace lib {
template<class> struct List {};
} // namespace lib
template<template<class> class X, class T> int pick(Key<X>, T) { return 1; }
template<class T> int pick(Key<lib::List>, T) { return 42; }
int main() { return pick(Key<lib::List>{}, 1); }
