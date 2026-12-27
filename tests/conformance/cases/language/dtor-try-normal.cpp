/* cf-test
purpose = "Normal destruction does not enter any handler and still ends each subobject lifetime once."
clauses = ["except.pre", "except.ctor", "class.dtor"]
mode = "run"
result = 42
*/
int trace;
struct Part { ~Part() { trace += 2; } };
struct Value {
  Part p;
  ~Value() try { trace = 40; } catch (...) { trace = 1; }
};
int main() {
  { Value v; }
  return trace;
}
