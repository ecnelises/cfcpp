/* cf-test
purpose = "Compose template argument mappings through qualified names, namespace aliases, alias templates and a template template default."
clauses = ["temp.constr.atomic", "temp.constr.normal", "temp.constr.order", "temp.type", "temp.alias"]
mode = "run"
result = 42
*/
template<template<class> class C, class T>
concept Good = sizeof(C<T>) > 0;
namespace lib {
template<class T> struct Box { T value; };
template<class T> using Alias = Box<T>;
template<class T, template<class> class C = Box> concept Via = Good<C, T>;
template<class T> concept UseAlias = Good<Alias, T>;
}
namespace api = lib;
template<class T> requires lib::Via<T>
int from_default(T) { return 1; }
template<class T> requires (Good<api::Box, T> && sizeof(T) > 0)
int from_default(T) { return 20; }
template<class T> requires lib::UseAlias<T>
int from_alias(T) { return 2; }
template<class T> requires (Good<::lib::Alias, T> && sizeof(T) > 0)
int from_alias(T) { return 22; }
int main() { return from_default(1) + from_alias(2.0); }
