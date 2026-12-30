/* cf-test
purpose = "Reject a different template parameter kind in the definition."
clauses = ["temp.mem", "temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class U> struct A {
private:
  struct C {
    int f() { return 42; }
  };

public:
  template<class T> struct B;
};
template<class U> template<int T> struct A<U>::B : C {}; // cf-fail
int main() { return A<char>::B<int>{}.f(); }
