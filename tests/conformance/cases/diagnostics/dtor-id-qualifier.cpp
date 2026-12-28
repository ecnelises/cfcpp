/* cf-test
purpose = "The final template-id must match the explicitly selected specialization."
clauses = ["expr.prim.id.dtor", "class.dtor"]
mode = "diagnose"
code = "E.dtor.type"
*/
template<typename T = int> struct Box {
  T *value;
  ~Box() { *value += 2; }
};
void bad(Box<int> *p) {
  p->Box<int>::~Box<long>(); // cf-fail
}
