/* cf-test
purpose = "Reject a repeated pack of template template parameters."
clauses = ["temp.spec.partial.general", "temp.spec", "temp.arg.template"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec", "temp.arg.template"]
*/
template<template<class...> class... X> inline constexpr int result = 0;
template<template<class...> class... Y> inline constexpr int result<Y...> = 42; // cf-fail
int main() { return 42; }
