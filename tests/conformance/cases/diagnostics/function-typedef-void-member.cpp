/* cf-test
purpose = "Reject a member typedef whose dependent parameter becomes void."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct Box {
  typedef int F(T); // cf-fail
};
Box<void>::F *p;
int main() { return 42; }
