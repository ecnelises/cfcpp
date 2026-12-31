/* cf-test
purpose = "Instantiate an inherited conversion to a callable type in a dependent call."
clauses = ["over.call.object", "class.conv.fct", "temp.inst"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
template<class F> struct Holder {
  F fn;
  operator F() const { return fn; }
};
template<class F> struct Option : Holder<F> {};
template<class C> int run(C cb) { return cb(40); }
int main() { return run(Option<Fn>{{add}}); }
