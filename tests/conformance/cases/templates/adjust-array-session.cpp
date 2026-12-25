/* cf-test
purpose = "An ordinary member template can receive argument strings through an adjusted array parameter."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
struct Session {
  template<class T> int run(int argc, T const * const argv[]) {
    return argc + argv[0][0];
  }
};
int main() {
  char text[]{41, 0};
  char *arg = text;
  return Session{}.run(1, &arg);
}
