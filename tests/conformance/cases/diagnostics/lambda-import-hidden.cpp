/* cf-test
purpose = "Exclude an enclosing member when the imported function is not viable"
clauses = ["basic.lookup.unqual", "namespace.udecl", "expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.overload.none"
*/
namespace lib {
void call();
}
struct S {
  void call(int);
  void run() {
    [this] {
      using lib::call;
      call(1); // cf-fail
    }();
  }
};
