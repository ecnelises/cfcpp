/* cf-test
purpose = "A template and its argument are both deduced from the class template specialization of an argument."
clauses = ["temp.arg.template","temp.deduct.type","temp.deduct.call"]
mode = "run"
result = 42
*/
namespace ns {
template<class T> struct Cell { T data; };
}
template<template<class> class C, class U> int read(const C<U>& view) {
    C<int> copy{view.data};
    return copy.data;
}
int main() { return read(ns::Cell<int>{42}); }
