/* cf-test
purpose = "Select a dependent member type in each element of an imported pack."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_member.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_member;
struct A {
  using type = long long;
};
struct B {
  using type = short;
};
struct Target {
  template<class... V> int run() { return (sizeof(V) + ... + 32); }
};
int main() {
  Target x;
  return eval(x, A(), B());
}
