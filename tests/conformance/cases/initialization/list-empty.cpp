/* cf-test
purpose = "An empty list prefers default construction where possible and otherwise forms an empty initializer_list argument."
clauses = ["over.match.list","dcl.init.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct A {
    int n;
    A(std::initializer_list<int>) : n(1) {}
    A() : n(20) {}
};
struct B {
    int n;
    B(std::initializer_list<int> xs) : n(xs.size() + 22) {}
};
int main() { return A{}.n + B{}.n; }
