/* cf-test
purpose = "A member template can take the address of another member as a constant template argument."
clauses = ["over.over", "temp.arg.nontype", "expr.mptr.oper"]
mode = "run"
result = 42
*/
struct Source { int get(int i) { return 40 + i; } };
struct Adapter {
  using Input = int (Source::*)(int);
  template<Input P> int invoke(int i) {
    Source src;
    return (src.*P)(i);
  }
};
using Operation = int (Adapter::*)(int);
Operation op = &Adapter::invoke<&Source::get>;
int main() { Adapter a; return (a.*op)(2); }
