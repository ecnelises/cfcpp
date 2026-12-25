/* cf-test
purpose = "A template template argument, type and converted constant can be inspected and substituted together."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.arg.template", "temp.alias"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, int N> struct Box { T values[N]; };
template<template<class, int> class C, class T, int N> using Wrap = C<T, N>;
constexpr auto r = substitute(^^Wrap, {^^Box, ^^char, reflect_constant(42u)});
static_assert(r == ^^Wrap<Box, char, 42>);
static_assert(template_arguments_of(r)[0] == ^^Box);
static_assert(dealias(r) == ^^Box<char, 42>);
int main() { return sizeof(typename [:r:]); }
