/* cf-test
purpose = "A member pointer names the same class after its definition is required."
clauses = ["temp.inst","dcl.mptr"]
mode = "run"
result = 42
*/
template <class T> struct A {
  int x;
};
using Mem = int A<int>::*;
int main() {
  A<int> a{42};
  Mem p = &A<int>::x;
  return a.*p;
}
