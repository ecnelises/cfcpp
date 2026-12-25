/* cf-test
purpose = "A template argument retains its declaration and works with a dependent function result."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.arg.template"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> struct Box { T n; };
template<template<class> class C, class T>
constexpr C<T> make(T n) { return C<T>{n}; }
constexpr auto r = substitute(^^make, {^^Box, ^^int});
static_assert(template_arguments_of(r)[0] == ^^Box);
static_assert(template_arguments_of(r)[1] == ^^int);
int main() { return [:r:](42).n; }
