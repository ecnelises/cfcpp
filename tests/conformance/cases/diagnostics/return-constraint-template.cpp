/* cf-test
purpose = "A concept that takes a template as its first parameter cannot constrain the expression type."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "diagnose"
code = "E.constraint.concept"
*/
template<template<class> class>
concept C = true;
static_assert(requires(int a) {
  { a } -> C; // cf-fail
});
int main() { return 42; }
