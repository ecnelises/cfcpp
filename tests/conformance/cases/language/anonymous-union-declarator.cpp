/* cf-test
purpose = "Do not inject names when a declarator follows the unnamed type."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
int main() {
  union {
    int a;
    int b;
  } obj, *ptr = &obj;
  obj.a = 40;
  int x = ptr->a;
  obj.b = 2;
  return x + obj.b;
}
