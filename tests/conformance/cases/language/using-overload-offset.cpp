/* cf-test
purpose = "Using overloads from two direct bases preserves each implicit object adjustment"
clauses = ["namespace.udecl","class.mi"]
mode = "run"
result = 42
*/
struct A {
  int n;
  int read(int) { return n; }
};
struct B {
  int value;
  int read(long) { return value; }
};
struct Both : A, B {
  using A::read;
  using B::read;
};
int main() {
  Both obj;
  obj.n = 40;
  obj.value = 2;
  return obj.read(0) + obj.read(0L);
}
