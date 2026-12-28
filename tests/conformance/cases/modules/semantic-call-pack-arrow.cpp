/* cf-test
purpose = "Select a member template through a pointer after expanding the type arguments."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_arrow.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_arrow;
struct Target {
  template<class... V> int run() { return (sizeof(V) + ... + 35); }
};
int main() {
  Target x;
  return eval(&x, 1, short(), 'a');
}
