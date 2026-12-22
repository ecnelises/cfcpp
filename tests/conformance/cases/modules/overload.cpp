/* cf-test
purpose = "Two independent module interfaces supply distinct overloads of one function name"
clauses = ["module.interface","over.match.best"]
mode = "run"
result = 42
units = ["units/over-int.cppm","units/over-long.cppm"]
*/
import over.integer;
import over.wide;
int main() { return choose(41) == 42 ? choose(21L) : 0; }
