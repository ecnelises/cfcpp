/* cf-test
purpose = "Preserve a pointer to an array with a dependent element type."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "dcl.array", "temp.variadic"]
units = ["units/semantic_decltype_ptrarray.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_ptrarray;
template<class... Ts> struct Seq {};
int verify(Seq<int (*)[2], short (*)[2], char (*)[2]>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
