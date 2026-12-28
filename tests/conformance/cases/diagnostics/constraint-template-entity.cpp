/* cf-test
purpose = "Two template arguments with the same local name in separate namespaces map an atom to different templates."
clauses = ["temp.constr.atomic", "temp.constr.normal", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<template<class> class C, class T>
concept Good = (sizeof(C<T>) == 4);
namespace lib {
template<class> struct Box { int data; };
template<class T> concept Via = Good<Box, T>;
}
namespace other {
template<class X> struct Box { X data; };
template<class T> concept Extra = Good<Box, T> && alignof(T) <= 8;
}
template<class T> requires lib::Via<T>
int select(T) { return 1; }
template<class T> requires other::Extra<T>
int select(T) { return 42; }
int main() {
  return select(0); // cf-fail
}
