/* cf-test
purpose = "An explicit converting constructor is invalid in a copy-list-initialized function argument."
clauses = ["dcl.init.list", "over.match.list", "expr.call"]
mode = "diagnose"
code = "E.init.explicit"
*/
template<class C, class T> int invoke(C f, T n) {
  return f({n}); // cf-fail
}
struct Box { explicit Box(int); };
struct Action { int operator()(Box) const; };
int main() { return invoke(Action{}, 42); }
