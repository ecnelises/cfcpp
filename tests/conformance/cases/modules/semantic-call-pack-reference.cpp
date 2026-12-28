/* cf-test
purpose = "Build a const reference pattern for each expanded type."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_reference.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_reference;
struct Target {
  template<class... V> int run() { return (sizeof(V) + ... + 35); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'c');
}
