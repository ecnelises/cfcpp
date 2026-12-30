/* cf-test
purpose = "Match both enclosing heads for a nested class template specialization."
clauses = ["temp.expl.spec", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class U> struct B {
    static int n;
  };
};
template<> template<> int A<int>::B<char>::n = 42;
int main() { return A<int>::B<char>::n; }
