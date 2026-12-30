/* cf-test
purpose = "Resolve inherited type access from a befriended function."
clauses = ["class.access.base", "class.friend"]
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
int read(B) { return B::I(42); }
int main() { return read(B{}); }
