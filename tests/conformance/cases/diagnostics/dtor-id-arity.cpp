/* cf-test
purpose = "Check the argument count of a destructor template-id."
clauses = ["expr.prim.id.dtor", "class.dtor"]
mode = "diagnose"
code = "E.template"
*/
template<typename T = int> struct Box {
  T *value;
  ~Box() { *value += 2; }
};
void bad(Box<int> *p) {
  p->~Box<int, long>(); // cf-fail
}
