/* cf-test
purpose = "A null pointer conversion must not read any run-time offsets."
clauses = ["class.mi","conv.ptr"]
mode = "run"
result = 42
*/
struct V {
  int n;
};
struct A : virtual V {};
struct D : A {};
int main() {
  D *p = nullptr;
  V *v = p;
  return v ? 1 : 42;
}
