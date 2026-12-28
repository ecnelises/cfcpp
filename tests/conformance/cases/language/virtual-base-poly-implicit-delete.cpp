/* cf-test
purpose = "Use the implicit derived destructor through a single deleting slot in the virtual base."
clauses = ["class.mi", "class.dtor", "expr.delete"]
mode = "run"
result = 42
*/
int trace;
struct Root {
  virtual ~Root() { trace += 2; }
};
struct Part {
  ~Part() { trace += 20; }
};
struct Arm : virtual Root {
  Part a;
};
struct More : Arm {
  Part b;
};
void dispose(Arm *a) { delete a; }
int main() {
  dispose(new More);
  return trace;
}
