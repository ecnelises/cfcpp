/* cf-test
purpose = "An alias template can be supplied as a type template argument and used to form a member declaration."
clauses = ["temp.arg.template","temp.alias"]
mode = "run"
result = 42
*/
template<class T> using Pointer = T*;
template<template<class> typename Wrapper> struct Handle {
    Wrapper<int> storage;
};
int main() {
    int i = 42;
    Handle<Pointer> view{&i};
    return *view.storage;
}
