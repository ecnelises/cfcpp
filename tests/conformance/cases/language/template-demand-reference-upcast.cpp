/* cf-test
purpose = "Instantiate the base list for binding a reference to a base subobject."
clauses = ["temp.inst","dcl.init.ref"]
mode = "run"
result = 42
*/
template <class T> struct A {
  int value;
};
template <class T> struct B : A<T> {};
A<int> &up(B<int> &p) { return p; }
int main() {
  B<int> b{{42}};
  return up(b).value;
}
