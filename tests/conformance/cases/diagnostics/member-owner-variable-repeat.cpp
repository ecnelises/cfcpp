/* cf-test
purpose = "Reject variable specializations that repeat different parts of the member pointer."
clauses = ["temp.deduct.partial", "temp.spec.partial.order"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.deduct.partial", "temp.class.order"]
*/
template<class T> struct Box {};
template<class...> inline constexpr int select = 0;
template<template<class> class X, class T, template<class> class Y>
inline constexpr int select<T X<T>::*, T Y<T>::*> = 1;
template<template<class> class X, class T, class U>
inline constexpr int select<T X<T>::*, U X<U>::*> = 42;
int main() { return select<int Box<int>::*, int Box<int>::*>; } // cf-fail
