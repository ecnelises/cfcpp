/* cf-test
purpose = "Preserve an argument reference through a class template and a nested alias."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic"]
units = ["units/semantic_decltype_seqalias.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_seqalias;
int verify(Seq<Seq<int *>, Seq<short *>, Seq<char *>>) { return 42; }
struct Target {
  template<class... V> int run() { return verify(Seq<V...>{}); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 'a');
}
