/* cf-test
purpose = "Reject a type definition in a member alias template."
clauses = ["dcl.typedef", "temp.alias"]
mode = "diagnose"
code = "E.alias.definition"
*/
struct C {
  template<class T> using A = struct B { // cf-fail
    T x;
  };
};
int main() { return 42; }
