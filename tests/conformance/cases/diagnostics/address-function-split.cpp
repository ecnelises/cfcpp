/* cf-test
purpose = "A more specialized result and a more specialized parameter do not supply a unique function."
clauses = ["over.over", "temp.deduct.partial", "temp.func.order"]
mode = "diagnose"
code = "E.overload.address"
*/
template<class T> int *get(T);
template<class T> T get(int*);
int *(*p)(int*) = &get; // cf-fail
