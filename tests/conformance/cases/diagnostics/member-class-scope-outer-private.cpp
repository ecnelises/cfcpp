/* cf-test
purpose = "Keep the nested class template inaccessible to unrelated callers."
clauses = ["temp.mem", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
template<class U> struct A {
private:
  struct C {
    int f() { return 42; }
  };

private:
  template<class T> struct B;
};
template<class U> template<class T> struct A<U>::B : C {};
int main() { return A<char>::B<int>{}.f(); } // cf-fail
