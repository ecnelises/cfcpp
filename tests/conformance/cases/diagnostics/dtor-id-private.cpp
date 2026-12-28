/* cf-test
purpose = "A template-id cannot bypass access to a private destructor."
clauses = ["expr.prim.id.dtor", "class.dtor"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> struct Box {
private:
  ~Box() {}
};
void bad(Box<int> &p) { p.~Box<int>(); } // cf-fail
int main() { return 42; }
