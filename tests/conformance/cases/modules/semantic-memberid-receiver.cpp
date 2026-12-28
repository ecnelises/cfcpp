/* cf-test
purpose = "Evaluate a receiver expression once when selecting a static member template."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_receiver.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_receiver;
int seen;
struct Target {
  template<int N> static int run(int v) { return N + v; }
};
Target &make() {
  ++seen;
  static Target t;
  return t;
}
int main() {
  int result = eval(make());
  return result + seen + 20;
}
