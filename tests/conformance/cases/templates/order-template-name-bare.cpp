/* cf-test
purpose = "Match two template template arguments without applying either of them."
clauses = ["temp.deduct.partial", "temp.arg.template"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<template<class> class T> struct Key {};
template<template<class> class X, template<class> class Y>
int pick(Key<X>, Key<Y>) {
  return 1;
}
template<template<class> class X> int pick(Key<X>, Key<X>) { return 42; }
int main() { return pick(Key<A>{}, Key<A>{}); }
