/* cf-test
purpose = "Allow a derived method to use the protected enumeration through its implicit object."
clauses = ["expr.ref", "class.protected"]
mode = "run"
result = 42
*/
struct Base {
protected:
  enum Detail { answer = 42 };
};
struct Child : Base {
  int read() const { return this->Detail::answer; }
};
int main() { return Child{}.read(); }
