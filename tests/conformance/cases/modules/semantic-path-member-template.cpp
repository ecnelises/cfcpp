/* cf-test
purpose = "Replay an explicit template-id on a qualified base after arrow lookup."
clauses = ["module.import", "expr.ref", "temp.names"]
mode = "run"
result = 42
units = ["units/semantic_path_member_template.cppm"]
*/
import semantic_path_member_template;

struct Base {
  template <int N> constexpr int offset(int i) { return i + N; }
};
struct D : Base {
  int offset(int) { return -1; }
};
int main() {
  D d;
  return read(&d);
}
