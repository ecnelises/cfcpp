/* cf-test
purpose = "A forwarded concept parameter that remains dependent in both declarations is ineligible for subsumption."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
mode = "diagnose"
years = [26]
code = "E.overload.ambiguous"
*/
template<class T> concept Sized = sizeof(T) > 0;
template<class T, template<class> concept C> concept Apply = C<T>;
template<template<class> concept P, class T> requires Apply<T, P>
int f(T);
template<template<class> concept Q, class U> requires (Apply<U, Q> && sizeof(U) < 8)
int f(U);
int main() { return f<Sized>(1); } // cf-fail
