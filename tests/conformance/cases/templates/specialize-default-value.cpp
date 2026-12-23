/* cf-test
purpose = "A defaulted integral argument can refer to another non-type parameter."
clauses = ["temp.param", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template <int I, int J = I + 3> struct Flag {
  int n = 0;
};
template <int I> struct Flag<I> {
  int n = 42;
};
int main() {
  if (Flag<2, 3>{}.n || Flag<0, 4>{}.n)
    return 1;
  return Flag<17, 20>{}.n;
}
