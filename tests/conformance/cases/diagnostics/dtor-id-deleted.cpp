/* cf-test
purpose = "A destructor template-id still requires a usable selected destructor."
clauses = ["expr.prim.id.dtor", "class.dtor"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
template<class T> struct Box {
  ~Box() = delete;
};
void bad(Box<int> &p) { p.~Box<int>(); } // cf-fail
int main() { return 42; }
