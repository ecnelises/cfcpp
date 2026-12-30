/* cf-test
purpose = "Reject an ordinary class definition for an existing member template."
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
template<class U> struct A<U>::B : C {}; // cf-fail
int main() { return A<char>::B<int>{}.f(); }
