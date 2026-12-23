/* cf-test
purpose = "An inaccessible assignment operator on an array element deletes the enclosing operation."
clauses = ["class.copy.assign"]
mode = "diagnose"
code = "E.assign.deleted"
*/
struct A {
private:
  A &operator=(const A &) = default;
};
struct B {
  A data[2];
};
int main() {
  B a, b;
  b = a; // cf-fail
}
