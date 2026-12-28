/* cf-test
purpose = "Apply qualifiers to a dependent member and its pointer in the same expansion."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_form_pack_qualified_member.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_qualified_member;
struct A {
  using type = long;
};
struct B {
  using type = short;
};
struct Target {
  template<class... Ts> int run() { return (sizeof(Ts) + ... + 26); }
};
int main() {
  Target x;
  return eval(x, A(), B());
}
