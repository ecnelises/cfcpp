/* cf-test
purpose = "Check the leading return type in the befriended function context."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
struct A {
protected:
  using I = int;
};
struct B : A {
  friend int read(B);
};
B::I read(B) { return 42; }
int main() { return read(B{}); }
