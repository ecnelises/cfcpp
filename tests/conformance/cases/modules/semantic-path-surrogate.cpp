/* cf-test
purpose = "Use an inherited conversion to a function pointer from an imported template."
clauses = ["module.import", "over.call.object", "class.conv.fct"]
mode = "run"
result = 42
units = ["units/semantic_path_surrogate.cppm"]
*/
import semantic_path_surrogate;

struct Box {
  int value;
};
int read(Box b) { return b.value + 2; }
struct Provider {
  using Ptr = int (*)(Box);
  operator Ptr() const { return &read; }
};
struct Action : Provider {};
int main() {
  Action f;
  return apply(f);
}
