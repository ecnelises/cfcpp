/* cf-test
purpose = "Reject a duplicate definition before using the nested class."
clauses = ["temp.mem", "basic.def.odr"]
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
template<class U> template<class T> struct A<U>::B : C {};
template<class U> template<class T> struct A<U>::B {}; // cf-fail
int main() { return A<char>::B<int>{}.f(); }
