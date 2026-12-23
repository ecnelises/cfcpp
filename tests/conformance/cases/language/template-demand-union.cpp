/* cf-test
purpose = "Preserve the class key of a union template over aliases."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> union U {
  T a;
  T b;
};
using V = U<int>;
int main() {
  V v{42};
  return v.a;
}
