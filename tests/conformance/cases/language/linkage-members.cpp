/* cf-test
purpose = "Member functions and static data members keep C++ names inside a C language specification."
clauses = ["dcl.link", "class.static.data"]
mode = "run"
result = 42
*/
extern "C" {
struct A {
  static int n;
  static int read() { return n; }
};
struct B {
  static int n;
  static int read() { return n; }
};
int A::n = 19;
int B::n = 23;
int n = 0;
}
int main() { return A::read() + B::read() + n; }
