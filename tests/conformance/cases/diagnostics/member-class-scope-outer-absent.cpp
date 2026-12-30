/* cf-test
purpose = "Diagnose a missing member in a dependent enclosing class."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class U> struct A {
private:
  struct C {
    int f() { return 42; }
  };

public:
};
template<class U> template<class T> struct A<U>::B : C {}; // cf-fail
int main() { return A<char>::B<int>{}.f(); }
