/* cf-test
purpose = "Distinguish two specializations with the same template name."
clauses = ["expr.prim.id.dtor", "class.dtor"]
mode = "diagnose"
code = "E.dtor.type"
*/
template<typename T = int> struct Box {
  T *value;
  ~Box() { *value += 2; }
};
void bad(Box<int> *p) {
  p->~Box<long>(); // cf-fail
}
