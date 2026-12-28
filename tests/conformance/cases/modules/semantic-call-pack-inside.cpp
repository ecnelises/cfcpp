/* cf-test
purpose = "An inner template-id consumes its own pack and contributes one argument."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_inside.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_inside;
struct Target {
  template<class... V> int run() { return (sizeof(V) + ... + 38); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'c');
}
