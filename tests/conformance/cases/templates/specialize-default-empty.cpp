/* cf-test
purpose = "An empty template argument list can match an entirely defaulted primary."
clauses = ["temp.param", "temp.expl.spec", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template <class T = char, class U = T *, int Count = sizeof(T)> struct Data {
  int n = 0;
};
template <> struct Data<> {
  int n = 42;
};
int main() {
  if (Data<int>{}.n || Data<char, char *, 2>{}.n)
    return 1;
  return Data<char, char *, 1>{}.n;
}
