/* cf-test
purpose = "Bind an alias template in the provider before expanding its arguments."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_alias;
struct Target {
  template<class... V> int run() { return (sizeof(V) + ... + 18); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'c');
}
