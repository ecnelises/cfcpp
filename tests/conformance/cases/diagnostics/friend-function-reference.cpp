/* cf-test
purpose = "The referred-to type must have matching cv-qualification."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
int f(const int &);
}
namespace B {
class X {
  friend int L::f(int &); // cf-fail
};
} // namespace B
int main() { return 42; }
