/* cf-test
purpose = "Dispatch delete through an arm that overrides a destructor inherited from a virtual base."
clauses = ["class.mi", "class.dtor", "expr.delete"]
mode = "run"
result = 42
*/
int trace;
struct Root {
  virtual ~Root() { trace = trace * 10 + 2; }
};
struct Arm : virtual Root {
  int x = 13;
  ~Arm() override { trace = trace * 10 + 4; }
};
struct More : Arm {
  int y = 11;
  ~More() override { trace = 1; }
};
void dispose(Arm *p) { delete p; }
int main() {
  dispose(new More);
  if (trace != 142)
    return 1;
  trace = 0;
  dispose(new Arm);
  return trace;
}
