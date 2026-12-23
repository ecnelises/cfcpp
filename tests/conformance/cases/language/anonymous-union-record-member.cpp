/* cf-test
purpose = "Use an elaborated class name that refers to an existing type."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
struct E {
  int n;
};
struct A {
  union {
    struct E e;
    int i;
  };
};
int main() {
  A a{.e = {42}};
  return a.e.n;
}
