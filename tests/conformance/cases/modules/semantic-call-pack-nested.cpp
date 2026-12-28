/* cf-test
purpose = "Expand nested class template specializations as complete arguments."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_nested;
struct Target {
  template<class... V> int run() { return (sizeof(V) + ... + 35); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'c');
}
