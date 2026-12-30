/* cf-test
purpose = "Define the constructor of an aliased nested class."
clauses = ["class.qual", "class.ctor"]
mode = "run"
result = 42
*/
struct A {
  struct Q {
    Q();
    int n;
  };
};
using B = A::Q;
B::Q() : n(42) {}
int main() { return B{}.n; }
