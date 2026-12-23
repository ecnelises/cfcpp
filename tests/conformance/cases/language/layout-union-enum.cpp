/* cf-test
purpose = "Compatible enum alternatives allow the common sequence to extend through the following integer."
clauses = ["class.mem","class.union","dcl.enum"]
mode = "run"
result = 42
*/
enum class First : unsigned char { zero };
enum class Other : unsigned char { start };
struct A {
  First key;
  int value;
};
struct B {
  Other tag;
  int count;
};
union U {
  A a;
  B b;
};
int main() {
  U u{{First::zero, 42}};
  return u.b.count;
}
