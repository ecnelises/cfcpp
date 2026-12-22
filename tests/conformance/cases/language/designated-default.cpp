/* cf-test
purpose = "Aggregate elements omitted by designators use their default member initializers."
clauses = ["dcl.init.aggr"]
mode = "run"
result = 42
*/
struct S { int x = 5; int y; int z = 4; };
int main() {
    S s{.y{33}};
    return s.x + s.y + s.z;
}
