/* cf-test
purpose = "Require a definition after the qualified name."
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
  template<class T> struct B;
};
template<class U> template<class T> struct A<U>::B; // cf-fail
int main() { return A<char>::B<int>{}.f(); }
