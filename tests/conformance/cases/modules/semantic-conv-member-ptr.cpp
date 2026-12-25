/* cf-test
purpose = "Round-trip conversion operators, data/function member pointers, and null member pointer constants through semantic module interfaces."
clauses = ["module.interface", "class.conv.fct", "dcl.mptr"]
mode = "run"
result = 42
units = ["units/semantic_conv_member_ptr.cppm"]
*/
import semantic_conv_member_ptr;

int main() {
  if (null_field != nullptr)
    return 1;
  Counter c{10, 5};
  ExplicitOnly eo{1};
  if (!c || !eo)
    return 2;
  int n = c;
  int a = c.*select_field(true);
  int b = read_field(c, &Counter::step);
  auto mp = get_adder();
  int d = (c.*mp)(2);
  return n + a + b + d + 5;
}
