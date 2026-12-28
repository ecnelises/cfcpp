/* cf-test
purpose = "Compare the substituted alias result with the receiver type."
clauses = ["expr.prim.id.dtor", "class.dtor"]
mode = "diagnose"
code = "E.dtor.type"
*/
template<typename T = int> struct Box {
  T *value;
  ~Box() { *value += 2; }
};
template<class U> using Cell = Box<U>;
void bad(Box<int> *p) {
  p->~Cell<long>(); // cf-fail
}
