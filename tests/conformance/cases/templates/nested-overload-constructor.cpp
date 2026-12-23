/* cf-test
purpose = "Keep ordinary nested constructors beside constructor templates."
clauses = ["temp.mem.class","class.nest","over.match.best"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct A {
  struct B {
    int val;
    B(T x) : val(x) {}
    template <class U> B(U *) : val(1) {}
  };
};
int main() {
  A<int>::B b{42};
  return b.val;
}
