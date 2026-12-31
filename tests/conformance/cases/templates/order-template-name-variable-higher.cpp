/* cf-test
purpose = "Match a template template argument inside a variable specialization."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T> struct A {};
template<template<class> class T> struct Key {};
template<class...> inline constexpr int result = 0;
template<template<template<class> class> class K, template<class> class X,
         template<class> class Y, class T>
inline constexpr int result<K<X>, Y<T>> = 1;
template<template<template<class> class> class K, template<class> class X,
         class T>
inline constexpr int result<K<X>, X<T>> = 42;
int main() { return result<Key<A>, A<int>>; }
