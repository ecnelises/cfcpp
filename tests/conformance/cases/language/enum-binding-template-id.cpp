/* cf-test
purpose = "Name a member enum through a class template specialization."
clauses = ["dcl.type.elab", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct A {
  enum E { v = 42 };
};
int main() {
  enum A<int>::E e = A<int>::v;
  return e;
}
