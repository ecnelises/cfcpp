/* cf-test
purpose = "A function parameter pack before the last parameter cannot absorb arguments by deduction."
clauses = ["temp.deduct.type", "temp.deduct.call", "temp.variadic"]
mode = "diagnose"
code = "E.overload.none"
*/
template <class... T, class U> int f(T... args, U last) { return last; }
int result = f(1, 2); // cf-fail
