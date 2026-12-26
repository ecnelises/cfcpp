/* cf-test
purpose = "Apply the implied extern to a directly contained C++ declaration, including an incomplete array."
clauses = ["dcl.link", "basic.def"]
mode = "run"
result = 42
*/
extern "C++" int values[];
extern "C++" const int n;
int values[2] = {20, 22};
const int n = 2;
int main() {
  static_assert(sizeof(values) == 2 * sizeof(int));
  return values[0] + values[n - 1];
}
