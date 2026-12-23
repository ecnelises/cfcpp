/* cf-test
purpose = "Computing an array layout first instantiates its element class."
clauses = ["temp.inst","dcl.array"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T value;
};
using A = Box<int>;
int main() {
  A a[2]{{10}, {32}};
  return a[0].value + a[1].value;
}
