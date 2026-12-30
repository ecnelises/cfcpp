/* cf-test
purpose = "Reach the class specialization through an alias."
clauses = ["temp.expl.spec", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int operator*() const { return 0; }
};
using B = A<int>;
template<> int B::operator*() const { return 42; }
int main() { return *B{}; }
