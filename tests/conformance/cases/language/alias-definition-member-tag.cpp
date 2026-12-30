/* cf-test
purpose = "Instantiate a named member class introduced by an alias."
clauses = ["dcl.typedef", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct C {
  using A = struct B {
    T x;
  };
};
int main() {
  C<int>::B b{42};
  C<int>::A a = b;
  return a.x;
}
