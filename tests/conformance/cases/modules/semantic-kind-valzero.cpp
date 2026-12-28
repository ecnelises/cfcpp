/* cf-test
purpose = "An empty constant pack can yield a template-id with no type arguments."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_valzero.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_valzero;
struct Target {
  template<class... U> int run() { return 42; }
};
int main() {
  Target x;
  return eval<>(x);
}
