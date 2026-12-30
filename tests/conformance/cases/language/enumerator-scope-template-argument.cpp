/* cf-test
purpose = "Pass an earlier enumerator as a constant template argument."
clauses = ["dcl.enum", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<int I> struct V {
  static constexpr int value = I + 2;
};
namespace M {
enum E : int { A = 40, B = V<M::A>::value };
}
int main() { return M::B; }
