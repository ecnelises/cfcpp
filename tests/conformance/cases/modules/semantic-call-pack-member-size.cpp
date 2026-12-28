/* cf-test
purpose = "Form a value argument from each substituted nested type."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_member_size.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_member_size;
struct A {
  using type = long long;
};
struct B {
  using type = short;
};
struct Target {
  template<int... Ns> int run() { return (Ns + ... + 32); }
};
int main() {
  Target x;
  return eval(x, A(), B());
}
