/* cf-test
purpose = "Retain initializer_list backing arrays in repeated implicit elements."
clauses = ["class.temporary", "dcl.init.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct A {
  std::initializer_list<int> list{42};
};
A a[2]{};
int main() { return *a[1].list.begin(); }
