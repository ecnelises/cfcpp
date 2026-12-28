/* cf-test
purpose = "Keep operator co_await distinct from a conversion function with the same return type in imported declarations."
clauses = ["module.interface", "over.oper", "class.conv.fct"]
units = ["units/semantic_await_op.cppm"]
mode = "run"
result = 42
*/
import semantic_await_op;
int main() {
  Value v{41};
  if (static_cast<int>(v) != 41)
    return 1;
  return v.operator co_await();
}
