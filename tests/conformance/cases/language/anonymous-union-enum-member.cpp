/* cf-test
purpose = "Use an elaborated enum name that refers to an existing type."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
enum class E { n = 42 };
struct A {
  union {
    enum E e;
    int i;
  };
};
int main() {
  A a{.e = E::n};
  return int(a.e);
}
